// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectCessionRater::IberiaProjectCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project cession");
    }
}

double IberiaProjectCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectCessionRater::baseRate(const IberiaProjectCessionInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_CESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaProjectCessionRater::validate(const IberiaProjectCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaProjectCessionRater::rateSurchargeByAge(const IberiaProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CESSION.SURCHARGEBYAGE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCessionRater::rateReserveByRoute(const IberiaProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CESSION.RESERVEBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCessionRater::rateSurchargeByClass(const IberiaProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CESSION.SURCHARGEBYCLASS", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCessionRater::rateLoadingByAge(const IberiaProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CESSION.LOADINGBYAGE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCessionRater::rateLoadingForTerm(const IberiaProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CESSION.LOADINGFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCessionRater::rateBrokerageByAge(const IberiaProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CESSION.BROKERAGEBYAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCessionRater::rateBrokerageForPeril(const IberiaProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CESSION.BROKERAGEFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCessionRater::rateLevyForTerm(const IberiaProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CESSION.LEVYFORTERM", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCessionRater::rateDiscountByAge(const IberiaProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CESSION.DISCOUNTBYAGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCessionRater::rateExcessByAge(const IberiaProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CESSION.EXCESSBYAGE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCessionRater::rateLevyByClass(const IberiaProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CESSION.LEVYBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCessionRater::rateSurchargeByRoute(const IberiaProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CESSION.SURCHARGEBYROUTE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectCessionRater::rateReserveForTerm(const IberiaProjectCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_CESSION.RESERVEFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
