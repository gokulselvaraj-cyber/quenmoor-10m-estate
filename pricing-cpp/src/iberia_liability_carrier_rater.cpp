// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityCarrierRater::IberiaLiabilityCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability carrier");
    }
}

double IberiaLiabilityCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityCarrierRater::baseRate(const IberiaLiabilityCarrierInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> IberiaLiabilityCarrierRater::validate(const IberiaLiabilityCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaLiabilityCarrierRater::rateExcessForPeril(const IberiaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CARRIER.EXCESSFORPERIL", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCarrierRater::rateCommission(const IberiaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CARRIER.COMMISSION", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCarrierRater::rateCommissionByClass(const IberiaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CARRIER.COMMISSIONBYCLASS", 1.10);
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

double IberiaLiabilityCarrierRater::rateLoadingByClass(const IberiaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CARRIER.LOADINGBYCLASS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCarrierRater::rateSurchargeByClass(const IberiaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CARRIER.SURCHARGEBYCLASS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCarrierRater::rateSurchargeByRoute(const IberiaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CARRIER.SURCHARGEBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCarrierRater::rateLevyByRoute(const IberiaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CARRIER.LEVYBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityCarrierRater::rateDiscountByAge(const IberiaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CARRIER.DISCOUNTBYAGE", 1.10);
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

double IberiaLiabilityCarrierRater::rateBrokerageByRoute(const IberiaLiabilityCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_CARRIER.BROKERAGEBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
