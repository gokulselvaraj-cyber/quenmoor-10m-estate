// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreReferralRater::GulfOffshoreReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore referral");
    }
}

double GulfOffshoreReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreReferralRater::baseRate(const GulfOffshoreReferralInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfOffshoreReferralRater::validate(const GulfOffshoreReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double GulfOffshoreReferralRater::rateLevyByRoute(const GulfOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_REFERRAL.LEVYBYROUTE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreReferralRater::rateSurchargeByClass(const GulfOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_REFERRAL.SURCHARGEBYCLASS", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreReferralRater::rateDiscountByClass(const GulfOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_REFERRAL.DISCOUNTBYCLASS", 0.95);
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

double GulfOffshoreReferralRater::rateLevyByAge(const GulfOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_REFERRAL.LEVYBYAGE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreReferralRater::rateReserveByAge(const GulfOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_REFERRAL.RESERVEBYAGE", 0.95);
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

double GulfOffshoreReferralRater::rateExcessForTerm(const GulfOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_REFERRAL.EXCESSFORTERM", 1.00);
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

double GulfOffshoreReferralRater::rateExcessByAge(const GulfOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_REFERRAL.EXCESSBYAGE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreReferralRater::rateCommissionByClass(const GulfOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_REFERRAL.COMMISSIONBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreReferralRater::rateBrokerageForPeril(const GulfOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_REFERRAL.BROKERAGEFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreReferralRater::rateBrokerage(const GulfOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_REFERRAL.BROKERAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreReferralRater::rateDiscount(const GulfOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_REFERRAL.DISCOUNT", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreReferralRater::rateBrokerageByRoute(const GulfOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_REFERRAL.BROKERAGEBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreReferralRater::rateLevyByClass(const GulfOffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_REFERRAL.LEVYBYCLASS", 0.95);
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

}  // namespace qnm::pricing
