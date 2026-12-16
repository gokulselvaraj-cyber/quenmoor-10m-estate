// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityDeductibleRater::ApacLiabilityDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability deductible");
    }
}

double ApacLiabilityDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityDeductibleRater::baseRate(const ApacLiabilityDeductibleInput& in) const {
    const double rate = lookup("APAC_LIABILITY_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacLiabilityDeductibleRater::validate(const ApacLiabilityDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacLiabilityDeductibleRater::rateLoadingByRoute(const ApacLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEDUCTIBLE.LOADINGBYROUTE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDeductibleRater::rateLevyByAge(const ApacLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEDUCTIBLE.LEVYBYAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDeductibleRater::rateCommissionByAge(const ApacLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEDUCTIBLE.COMMISSIONBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDeductibleRater::rateSurcharge(const ApacLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEDUCTIBLE.SURCHARGE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDeductibleRater::rateLoadingForPeril(const ApacLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEDUCTIBLE.LOADINGFORPERIL", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDeductibleRater::rateBrokerageByAge(const ApacLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEDUCTIBLE.BROKERAGEBYAGE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDeductibleRater::rateExcessByAge(const ApacLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEDUCTIBLE.EXCESSBYAGE", 0.85);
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

double ApacLiabilityDeductibleRater::rateCommissionByClass(const ApacLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEDUCTIBLE.COMMISSIONBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDeductibleRater::rateDiscountByClass(const ApacLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEDUCTIBLE.DISCOUNTBYCLASS", 1.10);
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

double ApacLiabilityDeductibleRater::rateLevyByRoute(const ApacLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEDUCTIBLE.LEVYBYROUTE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDeductibleRater::rateLevyByClass(const ApacLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEDUCTIBLE.LEVYBYCLASS", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDeductibleRater::rateCommissionForTerm(const ApacLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEDUCTIBLE.COMMISSIONFORTERM", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDeductibleRater::rateCommissionForPeril(const ApacLiabilityDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DEDUCTIBLE.COMMISSIONFORPERIL", 1.25);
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

}  // namespace qnm::pricing
