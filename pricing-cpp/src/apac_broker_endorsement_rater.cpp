// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerEndorsementRater::ApacBrokerEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker endorsement");
    }
}

double ApacBrokerEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerEndorsementRater::baseRate(const ApacBrokerEndorsementInput& in) const {
    const double rate = lookup("APAC_BROKER_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacBrokerEndorsementRater::validate(const ApacBrokerEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacBrokerEndorsementRater::rateReserveByAge(const ApacBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ENDORSEMENT.RESERVEBYAGE", 1.10);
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

double ApacBrokerEndorsementRater::rateLoadingByRoute(const ApacBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ENDORSEMENT.LOADINGBYROUTE", 0.85);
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

double ApacBrokerEndorsementRater::rateDiscountForTerm(const ApacBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ENDORSEMENT.DISCOUNTFORTERM", 1.00);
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

double ApacBrokerEndorsementRater::rateExcessByRoute(const ApacBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ENDORSEMENT.EXCESSBYROUTE", 0.95);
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

double ApacBrokerEndorsementRater::rateLoadingByClass(const ApacBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ENDORSEMENT.LOADINGBYCLASS", 1.00);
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

double ApacBrokerEndorsementRater::rateLoadingForPeril(const ApacBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ENDORSEMENT.LOADINGFORPERIL", 0.85);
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

double ApacBrokerEndorsementRater::rateSurchargeByAge(const ApacBrokerEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_ENDORSEMENT.SURCHARGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
