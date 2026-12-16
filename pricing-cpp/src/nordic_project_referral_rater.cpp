// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectReferralRater::NordicProjectReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project referral");
    }
}

double NordicProjectReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectReferralRater::baseRate(const NordicProjectReferralInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_REFERRAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicProjectReferralRater::validate(const NordicProjectReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicProjectReferralRater::rateExcessForPeril(const NordicProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_REFERRAL.EXCESSFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectReferralRater::rateLoadingForPeril(const NordicProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_REFERRAL.LOADINGFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectReferralRater::rateReserveByRoute(const NordicProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_REFERRAL.RESERVEBYROUTE", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectReferralRater::rateBrokerageByRoute(const NordicProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_REFERRAL.BROKERAGEBYROUTE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectReferralRater::rateBrokerage(const NordicProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_REFERRAL.BROKERAGE", 0.85);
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

double NordicProjectReferralRater::rateDiscount(const NordicProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_REFERRAL.DISCOUNT", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectReferralRater::rateLevy(const NordicProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_REFERRAL.LEVY", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectReferralRater::rateCommissionByAge(const NordicProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_REFERRAL.COMMISSIONBYAGE", 1.00);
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

double NordicProjectReferralRater::rateReserve(const NordicProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_REFERRAL.RESERVE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
