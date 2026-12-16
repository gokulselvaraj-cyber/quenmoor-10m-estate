// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreReferralRater::OffshoreReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore referral");
    }
}

double OffshoreReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreReferralRater::baseRate(const OffshoreReferralInput& in) const {
    const double rate = lookup("OFFSHORE_REFERRAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> OffshoreReferralRater::validate(const OffshoreReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double OffshoreReferralRater::rateReserveForTerm(const OffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_REFERRAL.RESERVEFORTERM", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReferralRater::rateBrokerageByClass(const OffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_REFERRAL.BROKERAGEBYCLASS", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReferralRater::rateBrokerage(const OffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_REFERRAL.BROKERAGE", 1.25);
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

double OffshoreReferralRater::rateDiscountForTerm(const OffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_REFERRAL.DISCOUNTFORTERM", 1.25);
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

double OffshoreReferralRater::rateLevyByClass(const OffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_REFERRAL.LEVYBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReferralRater::rateDiscountForPeril(const OffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_REFERRAL.DISCOUNTFORPERIL", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReferralRater::rateLoadingByRoute(const OffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_REFERRAL.LOADINGBYROUTE", 1.00);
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

double OffshoreReferralRater::rateExcessForPeril(const OffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_REFERRAL.EXCESSFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReferralRater::rateCommissionByRoute(const OffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_REFERRAL.COMMISSIONBYROUTE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReferralRater::rateDiscountByClass(const OffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_REFERRAL.DISCOUNTBYCLASS", 0.95);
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

double OffshoreReferralRater::rateExcessByAge(const OffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_REFERRAL.EXCESSBYAGE", 0.85);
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

double OffshoreReferralRater::rateCommissionForTerm(const OffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_REFERRAL.COMMISSIONFORTERM", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReferralRater::rateBrokerageForPeril(const OffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_REFERRAL.BROKERAGEFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreReferralRater::rateSurchargeForPeril(const OffshoreReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_REFERRAL.SURCHARGEFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
