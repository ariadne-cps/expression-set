/***************************************************************************
 *            python/bindings/expression_set_submodule.cpp
 *
 *  Copyright  2026  Luca Geretti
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

/** @file python/bindings/expression_set_submodule.cpp
 *  @brief Expose expression-defined bounds and constraint sets to Python.
 */

#include "function/function.hpp"
#include "numeric_submodule.hpp"
#include "pybind11.hpp"
#include "set/function_set.hpp"
#include "symbolic/expression.hpp"
#include "symbolic/space.hpp"

#include "expression-set/expression_set.hpp"
#include "function-utilities.hpp"
using namespace Ariadne;

Void export_sets(pybind11::module &module) {
    pybind11::class_<RealExpressionConstraintSet> real_expression_constraint_set_class(module, "RealExpressionConstraintSet");
    real_expression_constraint_set_class.def(pybind11::init<List<ContinuousPredicate>>());
    real_expression_constraint_set_class.def("number_of_variables", [](const RealExpressionConstraintSet &set) { return set.variables().size(); });
    real_expression_constraint_set_class.def("number_of_constraints", [](const RealExpressionConstraintSet &set) { return set.constraints().size(); });
    real_expression_constraint_set_class.def("euclidean_set", &RealExpressionConstraintSet::euclidean_set);
    real_expression_constraint_set_class.def("__str__", &__cstr__<RealExpressionConstraintSet>);

    pybind11::class_<RealExpressionBoundedConstraintSet> real_expression_bounded_constraint_set_class(module, "RealExpressionBoundedConstraintSet");
    real_expression_bounded_constraint_set_class.def(pybind11::init<List<RealVariableInterval>, List<ContinuousPredicate>>());
    real_expression_bounded_constraint_set_class.def(pybind11::init<RealVariablesBox, RealExpressionConstraintSet>());
    real_expression_bounded_constraint_set_class.def("number_of_variables", [](const RealExpressionBoundedConstraintSet &set) { return set.variables().size(); });
    real_expression_bounded_constraint_set_class.def("number_of_constraints", [](const RealExpressionBoundedConstraintSet &set) { return set.constraints().size(); });
    real_expression_bounded_constraint_set_class.def("euclidean_set", (BoundedConstraintSet (RealExpressionBoundedConstraintSet::*)(const RealSpace &))&RealExpressionBoundedConstraintSet::euclidean_set);
    real_expression_bounded_constraint_set_class.def("__str__", &__cstr__<RealExpressionBoundedConstraintSet>);

    module.def("intersection", [](const RealVariablesBox &bx, const RealExpressionConstraintSet &cs) { return intersection(bx, cs); });

    module.def("make_box", (RealBox (*)(const RealSpace &, const RealVariablesBox &))&make_box);
    module.def("make_set", (RealBox (*)(const RealSpace &, const RealVariablesBox &))&make_box);
    module.def("make_set", (ConstraintSet (*)(const RealSpace &, const RealExpressionConstraintSet &))&make_set);
    module.def("make_set", (BoundedConstraintSet (*)(const RealSpace &, const RealExpressionBoundedConstraintSet &))&make_set);
    module.def("make_set", (BoundedConstraintSet (*)(const RealSpace &, const RealVariablesBox &, const RealExpressionConstraintSet &))&make_set);
    module.def("approximate_euclidean_set", &approximate_euclidean_set);

    pybind11::implicitly_convertible<List<ContinuousPredicate>, RealExpressionConstraintSet>();
}

Void expression_set_submodule(pybind11::module &module) { export_sets(module); }
