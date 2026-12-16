// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandReferralRater::ApacInlandReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland referral");
    }
}

double ApacInlandReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandReferralRater::baseRate(const ApacInlandReferralInput& in) const {
    const double rate = lookup("APAC_INLAND_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacInlandReferralRater::validate(const ApacInlandReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacInlandReferralRater::rateSurchargeByAge(const ApacInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_REFERRAL.SURCHARGEBYAGE", 1.25);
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

double ApacInlandReferralRater::rateReserve(const ApacInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_REFERRAL.RESERVE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReferralRater::rateLevyByAge(const ApacInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_REFERRAL.LEVYBYAGE", 1.00);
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

double ApacInlandReferralRater::rateBrokerageForPeril(const ApacInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_REFERRAL.BROKERAGEFORPERIL", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReferralRater::rateSurchargeByClass(const ApacInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_REFERRAL.SURCHARGEBYCLASS", 1.10);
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

double ApacInlandReferralRater::rateBrokerageByClass(const ApacInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_REFERRAL.BROKERAGEBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReferralRater::rateLoading(const ApacInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_REFERRAL.LOADING", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReferralRater::rateLoadingByRoute(const ApacInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_REFERRAL.LOADINGBYROUTE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandReferralRater::rateCommissionForTerm(const ApacInlandReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_REFERRAL.COMMISSIONFORTERM", 0.85);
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

}  // namespace qnm::pricing
