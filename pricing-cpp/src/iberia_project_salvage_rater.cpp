// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectSalvageRater::IberiaProjectSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project salvage");
    }
}

double IberiaProjectSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectSalvageRater::baseRate(const IberiaProjectSalvageInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> IberiaProjectSalvageRater::validate(const IberiaProjectSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double IberiaProjectSalvageRater::rateSurchargeForPeril(const IberiaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SALVAGE.SURCHARGEFORPERIL", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSalvageRater::rateReserve(const IberiaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SALVAGE.RESERVE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSalvageRater::rateCommissionForTerm(const IberiaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SALVAGE.COMMISSIONFORTERM", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSalvageRater::rateDiscountForTerm(const IberiaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SALVAGE.DISCOUNTFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSalvageRater::rateDiscountByClass(const IberiaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SALVAGE.DISCOUNTBYCLASS", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSalvageRater::rateDiscount(const IberiaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SALVAGE.DISCOUNT", 1.25);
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

double IberiaProjectSalvageRater::rateLoadingForTerm(const IberiaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SALVAGE.LOADINGFORTERM", 0.85);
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

double IberiaProjectSalvageRater::rateExcessByAge(const IberiaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SALVAGE.EXCESSBYAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSalvageRater::rateReserveByClass(const IberiaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SALVAGE.RESERVEBYCLASS", 1.10);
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

double IberiaProjectSalvageRater::rateLoading(const IberiaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SALVAGE.LOADING", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaProjectSalvageRater::rateExcessByRoute(const IberiaProjectSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_SALVAGE.EXCESSBYROUTE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
