// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilitySalvageRater::IberiaLiabilitySalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability salvage");
    }
}

double IberiaLiabilitySalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilitySalvageRater::baseRate(const IberiaLiabilitySalvageInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaLiabilitySalvageRater::validate(const IberiaLiabilitySalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaLiabilitySalvageRater::rateExcess(const IberiaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SALVAGE.EXCESS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySalvageRater::rateDiscountForPeril(const IberiaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SALVAGE.DISCOUNTFORPERIL", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySalvageRater::rateSurchargeByAge(const IberiaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SALVAGE.SURCHARGEBYAGE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySalvageRater::rateSurchargeForPeril(const IberiaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SALVAGE.SURCHARGEFORPERIL", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySalvageRater::rateSurchargeByRoute(const IberiaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SALVAGE.SURCHARGEBYROUTE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySalvageRater::rateCommissionForTerm(const IberiaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SALVAGE.COMMISSIONFORTERM", 1.10);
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

double IberiaLiabilitySalvageRater::rateLevyByAge(const IberiaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SALVAGE.LEVYBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySalvageRater::rateDiscountForTerm(const IberiaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SALVAGE.DISCOUNTFORTERM", 0.95);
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

double IberiaLiabilitySalvageRater::rateLoadingByAge(const IberiaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SALVAGE.LOADINGBYAGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySalvageRater::rateBrokerageForTerm(const IberiaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SALVAGE.BROKERAGEFORTERM", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySalvageRater::rateLevyForTerm(const IberiaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SALVAGE.LEVYFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySalvageRater::rateReserveByAge(const IberiaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SALVAGE.RESERVEBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilitySalvageRater::rateExcessByAge(const IberiaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_SALVAGE.EXCESSBYAGE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
