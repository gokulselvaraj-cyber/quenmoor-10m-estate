// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/project_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ProjectReferralRater::ProjectReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for project referral");
    }
}

double ProjectReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ProjectReferralRater::baseRate(const ProjectReferralInput& in) const {
    const double rate = lookup("PROJECT_REFERRAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> ProjectReferralRater::validate(const ProjectReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ProjectReferralRater::rateSurchargeByAge(const ProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_REFERRAL.SURCHARGEBYAGE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReferralRater::rateSurchargeByClass(const ProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_REFERRAL.SURCHARGEBYCLASS", 1.25);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReferralRater::rateBrokerageForTerm(const ProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_REFERRAL.BROKERAGEFORTERM", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReferralRater::rateExcessByClass(const ProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_REFERRAL.EXCESSBYCLASS", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReferralRater::rateLevyForPeril(const ProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_REFERRAL.LEVYFORPERIL", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReferralRater::rateDiscountForTerm(const ProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_REFERRAL.DISCOUNTFORTERM", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReferralRater::rateReserveForPeril(const ProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_REFERRAL.RESERVEFORPERIL", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReferralRater::rateBrokerageByAge(const ProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_REFERRAL.BROKERAGEBYAGE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReferralRater::rateCommissionForPeril(const ProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_REFERRAL.COMMISSIONFORPERIL", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReferralRater::rateReserveByClass(const ProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_REFERRAL.RESERVEBYCLASS", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ProjectReferralRater::rateLoading(const ProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("PROJECT_REFERRAL.LOADING", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
