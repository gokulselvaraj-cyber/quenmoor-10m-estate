// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_liability_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfLiabilityCarrierRater::GulfLiabilityCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf liability carrier");
    }
}

double GulfLiabilityCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfLiabilityCarrierRater::baseRate(const GulfLiabilityCarrierInput& in) const {
    const double rate = lookup("GULF_LIABILITY_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfLiabilityCarrierRater::validate(const GulfLiabilityCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double GulfLiabilityCarrierRater::rateDiscountByRoute(const GulfLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CARRIER.DISCOUNTBYROUTE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityCarrierRater::rateSurchargeByRoute(const GulfLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CARRIER.SURCHARGEBYROUTE", 1.25);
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

double GulfLiabilityCarrierRater::rateReserve(const GulfLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CARRIER.RESERVE", 1.25);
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

double GulfLiabilityCarrierRater::rateSurchargeByAge(const GulfLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CARRIER.SURCHARGEBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityCarrierRater::rateSurchargeForPeril(const GulfLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CARRIER.SURCHARGEFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityCarrierRater::rateSurchargeByClass(const GulfLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CARRIER.SURCHARGEBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityCarrierRater::rateLevyByRoute(const GulfLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CARRIER.LEVYBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityCarrierRater::rateBrokerageForPeril(const GulfLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CARRIER.BROKERAGEFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfLiabilityCarrierRater::rateCommissionByRoute(const GulfLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_LIABILITY_CARRIER.COMMISSIONBYROUTE", 1.25);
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

}  // namespace qnm::pricing
