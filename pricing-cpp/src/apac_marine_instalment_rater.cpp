// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineInstalmentRater::ApacMarineInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine instalment");
    }
}

double ApacMarineInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineInstalmentRater::baseRate(const ApacMarineInstalmentInput& in) const {
    const double rate = lookup("APAC_MARINE_INSTALMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacMarineInstalmentRater::validate(const ApacMarineInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacMarineInstalmentRater::rateBrokerageForPeril(const ApacMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSTALMENT.BROKERAGEFORPERIL", 1.25);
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

double ApacMarineInstalmentRater::rateLevyForPeril(const ApacMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSTALMENT.LEVYFORPERIL", 1.00);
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

double ApacMarineInstalmentRater::rateCommissionForTerm(const ApacMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSTALMENT.COMMISSIONFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineInstalmentRater::rateSurchargeByAge(const ApacMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSTALMENT.SURCHARGEBYAGE", 1.10);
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

double ApacMarineInstalmentRater::rateReserve(const ApacMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSTALMENT.RESERVE", 1.10);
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

double ApacMarineInstalmentRater::rateLoadingForTerm(const ApacMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSTALMENT.LOADINGFORTERM", 0.85);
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

double ApacMarineInstalmentRater::rateReserveForPeril(const ApacMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSTALMENT.RESERVEFORPERIL", 0.85);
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

double ApacMarineInstalmentRater::rateCommissionForPeril(const ApacMarineInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_INSTALMENT.COMMISSIONFORPERIL", 0.95);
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

}  // namespace qnm::pricing
