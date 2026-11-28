/***************************************************************************
 *            expression-set/expression_set.hpp
 *
 *  Copyright  2011-20  Pieter Collins
 *
 ****************************************************************************/

/*
 *  This file is part of Ariadne Expression Set.
 *
 *  Ariadne Expression Set is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  Ariadne Expression Set is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with Ariadne Expression Set. If not, see <https://www.gnu.org/licenses/>.
 */

/** @file expression-set/expression_set.hpp
 *  @brief Constraint sets, variable intervals, points and boxes defined using symbolic expressions.
 */

#ifndef ARIADNE_EXPRESSION_SET_HPP
#define ARIADNE_EXPRESSION_SET_HPP

#include <iostream>

#include "algebra/declarations.hpp"
#include "function/declarations.hpp"
#include "geometry/box.hpp"
#include "geometry/declarations.hpp"
#include "numeric/declarations.hpp"
#include "numeric/floats.hpp"
#include "numeric/real.hpp"
#include "symbolic/assignment.hpp"
#include "symbolic/expression.hpp"
#include "symbolic/space.hpp"
#include "symbolic/variable.hpp"
#include "symbolic/variable_domains.hpp"
#include "utility/container.hpp"

namespace Ariadne {

template<class UB>
class Interval;
template<class IVL>
class Box;
template<class BS>
class ListSet;
class ConstraintSet;
class BoundedConstraintSet;

class ValidatedConstrainedImageSet;

template<class X>
class Variable;
typedef Variable<Real> RealVariable;
template<class X>
class Expression;
typedef Expression<Real> RealExpression;
template<class X>
class Space;
typedef Space<Real> RealSpace;

template<class UB>
class VariableInterval;
template<class IVL>
class VariablesBox;

typedef VariableInterval<Real> RealVariableInterval;
typedef VariablesBox<RealInterval> RealVariablesBox;
typedef VariablesBox<ExactIntervalType> ExactVariablesBoxType;

class RealExpressionConstraintSet;
class RealExpressionBoundedConstraintSet;

/** @brief Collect identifiers referenced by a collection of variable bounds. */
Set<Identifier> variables(const Map<RealVariable, RealInterval>& bnds);
/** @brief Collect identifiers referenced by a collection of variable bounds. */
Set<Identifier> variables(const List<RealVariableInterval>& bnds);
/** @brief Collect the variables referenced by the predicates. */
Set<Identifier> arguments(const List<ContinuousPredicate>& c);

/** @brief Enclose the given real interval with exact bounds. */
ExactIntervalType over_approximation(RealInterval ivl);
/** @brief Construct an exact interval contained in the given interval. */
ExactIntervalType under_approximation(RealInterval ivl);
/** @brief Approximate an interval using exact bounds. */
ExactIntervalType approximation(RealInterval ivl);
/** @brief Enclose the variable box with exact interval bounds. */
ExactVariablesBoxType over_approximation(const RealVariablesBox& ebx);
/** @brief Approximate variable bounds with exact intervals. */
ExactVariablesBoxType approximation(const RealVariablesBox& ebx);
/** @brief Construct an exact inner approximation of the variable box. */
ExactVariablesBoxType under_approximation(const RealVariablesBox& ebx);

/** @brief Construct a validated Euclidean representation of an expression-defined constraint set. */
ValidatedConstrainedImageSet approximate_euclidean_set(const RealExpressionBoundedConstraintSet& set, const RealSpace& space);

/** @brief Combine predicate results by disjunction, short-circuiting when definitely true. */
template<class C, class P>
decltype(auto) any(const C& c, const P& p) {
    typedef decltype(p(*c.begin())) R;
    R r = false;
    for (auto e: c) {
        r = r or p(e);
        if (definitely(r)) {
            return r;
        }
    }
    return r;
}
/** @brief Combine predicate results by conjunction, short-circuiting when definitely false. */
template<class C, class P>
decltype(auto) all(const C& c, const P& p) {
    typedef decltype(p(*c.begin())) R;
    R r = true;
    for (auto e: c) {
        r = r and p(e);
        if (definitely(not r)) {
            return r;
        }
    }
    return r;
}

//! \ingroup ExpressionSetSubModule
//! \brief A set defined as the preimage of a box under a continuous function.
//! The set is described as \f$S=g^{-1}(C)\f$ where \f$g\f$ the constraint function and \f$C\f$ the codomain.
class RealExpressionConstraintSet {
    List<ContinuousPredicate> _constraints;

  public:
    RealExpressionConstraintSet(const List<ContinuousPredicate>& constraints);
    Set<RealVariable> variables() const { return Set<RealVariable>(arguments(this->_constraints)); }
    const List<ContinuousPredicate>& constraints() const { return this->_constraints; }
    ConstraintSet euclidean_set(const RealSpace& space) const;
    friend OutputStream& operator<<(OutputStream& os, const RealExpressionConstraintSet& eset);

    friend RealExpressionBoundedConstraintSet intersection(const RealVariablesBox&, const RealExpressionConstraintSet&);
};

//! \ingroup ExpressionSetSubModule
//! \brief A set defined as the intersection of a box and the preimage of a box under a continuous function.
//! The set is described as \f$S=D\cap g^{-1}(C)\f$ where \f$D\f$ is the domain, \f$g\f$ the constraint function and \f$C\f$ the codomain.
class RealExpressionBoundedConstraintSet {
    Map<RealVariable, RealInterval> _bounds;
    List<ContinuousPredicate> _constraints;

  public:
    RealExpressionBoundedConstraintSet(const InitializerList<RealVariableInterval>& domain);
    RealExpressionBoundedConstraintSet(const InitializerList<RealVariableInterval>& domain, const InitializerList<ContinuousPredicate>& constraints);
    RealExpressionBoundedConstraintSet(const List<RealVariableInterval>& domain);
    RealExpressionBoundedConstraintSet(const List<RealVariableInterval>& domain, const List<ContinuousPredicate>& constraints);
    RealExpressionBoundedConstraintSet(const Map<RealVariable, RealInterval>& bounds);
    RealExpressionBoundedConstraintSet(const Map<RealVariable, RealInterval>& bounds, const List<ContinuousPredicate>& constraints);
    RealExpressionBoundedConstraintSet(const RealVariablesBox& box);
    RealExpressionBoundedConstraintSet(const RealVariablesBox& box, const RealExpressionConstraintSet& set);
    Set<RealVariable> variables() const { return this->_bounds.keys(); }
    Map<RealVariable, RealInterval> bounds() const { return this->_bounds; }
    const List<ContinuousPredicate>& constraints() const { return this->_constraints; }
    BoundedConstraintSet euclidean_set(const RealSpace& space) const;
    friend OutputStream& operator<<(OutputStream& os, const RealExpressionBoundedConstraintSet& eset);
};

/** @brief Construct a real box in the chosen variable order. */
RealBox make_box(const RealSpace&, const RealVariablesBox&);
/** @brief Convert a variable box to a real box in the chosen variable order. */
RealBox make_set(const RealSpace&, const RealVariablesBox&);
/** @brief Construct a constraint set in the specified variable space. */
ConstraintSet make_set(const RealSpace&, const RealExpressionConstraintSet&);
/** @brief Construct a bounded constraint set in the specified variable space. */
BoundedConstraintSet make_set(const RealSpace&, const RealExpressionBoundedConstraintSet&);
/** @brief Construct a bounded constraint set in the specified variable space. */
BoundedConstraintSet make_set(const RealSpace&, const RealVariablesBox&, const RealExpressionConstraintSet&);

} // namespace Ariadne

#endif
