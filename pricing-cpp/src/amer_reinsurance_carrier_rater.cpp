// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceCarrierRater::AmerReinsuranceCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance carrier");
    }
}

double AmerReinsuranceCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceCarrierRater::baseRate(const AmerReinsuranceCarrierInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerReinsuranceCarrierRater::validate(const AmerReinsuranceCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double AmerReinsuranceCarrierRater::rateBrokerageForPeril(const AmerReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CARRIER.BROKERAGEFORPERIL", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCarrierRater::rateSurchargeForPeril(const AmerReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CARRIER.SURCHARGEFORPERIL", 1.00);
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

double AmerReinsuranceCarrierRater::rateDiscountByAge(const AmerReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CARRIER.DISCOUNTBYAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCarrierRater::rateLevyByRoute(const AmerReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CARRIER.LEVYBYROUTE", 1.25);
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

double AmerReinsuranceCarrierRater::rateLevyByAge(const AmerReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CARRIER.LEVYBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCarrierRater::rateCommissionByClass(const AmerReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CARRIER.COMMISSIONBYCLASS", 1.10);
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

double AmerReinsuranceCarrierRater::rateLoadingForTerm(const AmerReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CARRIER.LOADINGFORTERM", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCarrierRater::rateDiscountByClass(const AmerReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CARRIER.DISCOUNTBYCLASS", 1.25);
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

double AmerReinsuranceCarrierRater::rateExcessByAge(const AmerReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CARRIER.EXCESSBYAGE", 1.25);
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

double AmerReinsuranceCarrierRater::rateReserve(const AmerReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CARRIER.RESERVE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCarrierRater::rateLoadingForPeril(const AmerReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CARRIER.LOADINGFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceCarrierRater::rateReserveForPeril(const AmerReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CARRIER.RESERVEFORPERIL", 1.10);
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

double AmerReinsuranceCarrierRater::rateLevyByClass(const AmerReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_CARRIER.LEVYBYCLASS", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
