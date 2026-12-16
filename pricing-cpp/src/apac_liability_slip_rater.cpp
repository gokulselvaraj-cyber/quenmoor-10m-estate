// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilitySlipRater::ApacLiabilitySlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability slip");
    }
}

double ApacLiabilitySlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilitySlipRater::baseRate(const ApacLiabilitySlipInput& in) const {
    const double rate = lookup("APAC_LIABILITY_SLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacLiabilitySlipRater::validate(const ApacLiabilitySlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacLiabilitySlipRater::rateSurchargeByRoute(const ApacLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SLIP.SURCHARGEBYROUTE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySlipRater::rateReserve(const ApacLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SLIP.RESERVE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySlipRater::rateLevyByAge(const ApacLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SLIP.LEVYBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySlipRater::rateBrokerageByAge(const ApacLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SLIP.BROKERAGEBYAGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySlipRater::rateLevyByRoute(const ApacLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SLIP.LEVYBYROUTE", 1.10);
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

double ApacLiabilitySlipRater::rateExcessForPeril(const ApacLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SLIP.EXCESSFORPERIL", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySlipRater::rateLoadingForTerm(const ApacLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SLIP.LOADINGFORTERM", 0.95);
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

double ApacLiabilitySlipRater::rateDiscountByRoute(const ApacLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SLIP.DISCOUNTBYROUTE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySlipRater::rateCommissionByAge(const ApacLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SLIP.COMMISSIONBYAGE", 0.95);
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

double ApacLiabilitySlipRater::rateDiscountByClass(const ApacLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SLIP.DISCOUNTBYCLASS", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilitySlipRater::rateExcessByClass(const ApacLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SLIP.EXCESSBYCLASS", 1.25);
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

double ApacLiabilitySlipRater::rateReserveByAge(const ApacLiabilitySlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_SLIP.RESERVEBYAGE", 1.00);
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

}  // namespace qnm::pricing
