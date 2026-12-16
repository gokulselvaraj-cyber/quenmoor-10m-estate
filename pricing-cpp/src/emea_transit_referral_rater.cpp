// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitReferralRater::EmeaTransitReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit referral");
    }
}

double EmeaTransitReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitReferralRater::baseRate(const EmeaTransitReferralInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_REFERRAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaTransitReferralRater::validate(const EmeaTransitReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double EmeaTransitReferralRater::rateDiscountForTerm(const EmeaTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_REFERRAL.DISCOUNTFORTERM", 0.95);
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

double EmeaTransitReferralRater::rateSurchargeByRoute(const EmeaTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_REFERRAL.SURCHARGEBYROUTE", 0.85);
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

double EmeaTransitReferralRater::rateDiscountByClass(const EmeaTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_REFERRAL.DISCOUNTBYCLASS", 0.85);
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

double EmeaTransitReferralRater::rateReserveForPeril(const EmeaTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_REFERRAL.RESERVEFORPERIL", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitReferralRater::rateLoadingByRoute(const EmeaTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_REFERRAL.LOADINGBYROUTE", 0.95);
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

double EmeaTransitReferralRater::rateBrokerage(const EmeaTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_REFERRAL.BROKERAGE", 1.00);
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

double EmeaTransitReferralRater::rateLevyByAge(const EmeaTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_REFERRAL.LEVYBYAGE", 1.00);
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

double EmeaTransitReferralRater::rateBrokerageByAge(const EmeaTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_REFERRAL.BROKERAGEBYAGE", 1.10);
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

double EmeaTransitReferralRater::rateBrokerageByRoute(const EmeaTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_REFERRAL.BROKERAGEBYROUTE", 0.85);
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

double EmeaTransitReferralRater::rateDiscountByRoute(const EmeaTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_REFERRAL.DISCOUNTBYROUTE", 1.25);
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

double EmeaTransitReferralRater::rateReserveByAge(const EmeaTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_REFERRAL.RESERVEBYAGE", 0.95);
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

double EmeaTransitReferralRater::rateExcessByAge(const EmeaTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_REFERRAL.EXCESSBYAGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitReferralRater::rateSurcharge(const EmeaTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_REFERRAL.SURCHARGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitReferralRater::rateSurchargeForTerm(const EmeaTransitReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_REFERRAL.SURCHARGEFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
