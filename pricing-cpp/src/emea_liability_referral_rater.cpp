// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityReferralRater::EmeaLiabilityReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability referral");
    }
}

double EmeaLiabilityReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityReferralRater::baseRate(const EmeaLiabilityReferralInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_REFERRAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityReferralRater::validate(const EmeaLiabilityReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaLiabilityReferralRater::rateBrokerageForPeril(const EmeaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_REFERRAL.BROKERAGEFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityReferralRater::rateReserveByRoute(const EmeaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_REFERRAL.RESERVEBYROUTE", 1.10);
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

double EmeaLiabilityReferralRater::rateCommissionByRoute(const EmeaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_REFERRAL.COMMISSIONBYROUTE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityReferralRater::rateSurchargeForPeril(const EmeaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_REFERRAL.SURCHARGEFORPERIL", 1.00);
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

double EmeaLiabilityReferralRater::rateBrokerageByRoute(const EmeaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_REFERRAL.BROKERAGEBYROUTE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityReferralRater::rateLevyByAge(const EmeaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_REFERRAL.LEVYBYAGE", 1.10);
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

double EmeaLiabilityReferralRater::rateReserveForTerm(const EmeaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_REFERRAL.RESERVEFORTERM", 1.25);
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

double EmeaLiabilityReferralRater::rateLevyForTerm(const EmeaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_REFERRAL.LEVYFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityReferralRater::rateExcessForPeril(const EmeaLiabilityReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_REFERRAL.EXCESSFORPERIL", 0.85);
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

}  // namespace qnm::pricing
