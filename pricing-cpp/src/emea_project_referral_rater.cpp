// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectReferralRater::EmeaProjectReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project referral");
    }
}

double EmeaProjectReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectReferralRater::baseRate(const EmeaProjectReferralInput& in) const {
    const double rate = lookup("EMEA_PROJECT_REFERRAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaProjectReferralRater::validate(const EmeaProjectReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double EmeaProjectReferralRater::rateBrokerageForTerm(const EmeaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_REFERRAL.BROKERAGEFORTERM", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectReferralRater::rateReserveForTerm(const EmeaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_REFERRAL.RESERVEFORTERM", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectReferralRater::rateBrokerageByRoute(const EmeaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_REFERRAL.BROKERAGEBYROUTE", 1.10);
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

double EmeaProjectReferralRater::rateDiscountByRoute(const EmeaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_REFERRAL.DISCOUNTBYROUTE", 1.25);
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

double EmeaProjectReferralRater::rateCommissionByClass(const EmeaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_REFERRAL.COMMISSIONBYCLASS", 1.25);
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

double EmeaProjectReferralRater::rateExcessForPeril(const EmeaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_REFERRAL.EXCESSFORPERIL", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectReferralRater::rateLoadingForPeril(const EmeaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_REFERRAL.LOADINGFORPERIL", 0.95);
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

double EmeaProjectReferralRater::rateExcessByRoute(const EmeaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_REFERRAL.EXCESSBYROUTE", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectReferralRater::rateLoadingByAge(const EmeaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_REFERRAL.LOADINGBYAGE", 1.00);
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

double EmeaProjectReferralRater::rateDiscountForTerm(const EmeaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_REFERRAL.DISCOUNTFORTERM", 0.85);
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

double EmeaProjectReferralRater::rateLoadingByClass(const EmeaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_REFERRAL.LOADINGBYCLASS", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectReferralRater::rateReserveByClass(const EmeaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_REFERRAL.RESERVEBYCLASS", 1.00);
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

double EmeaProjectReferralRater::rateLevy(const EmeaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_REFERRAL.LEVY", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectReferralRater::rateLoadingByRoute(const EmeaProjectReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_REFERRAL.LOADINGBYROUTE", 0.95);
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

}  // namespace qnm::pricing
