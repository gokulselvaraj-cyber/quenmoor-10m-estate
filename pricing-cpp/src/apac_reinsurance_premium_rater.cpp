// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsurancePremiumRater::ApacReinsurancePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance premium");
    }
}

double ApacReinsurancePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsurancePremiumRater::baseRate(const ApacReinsurancePremiumInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacReinsurancePremiumRater::validate(const ApacReinsurancePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacReinsurancePremiumRater::rateSurchargeByClass(const ApacReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PREMIUM.SURCHARGEBYCLASS", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsurancePremiumRater::rateDiscountForTerm(const ApacReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PREMIUM.DISCOUNTFORTERM", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsurancePremiumRater::rateLevyByClass(const ApacReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PREMIUM.LEVYBYCLASS", 0.95);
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

double ApacReinsurancePremiumRater::rateSurchargeByRoute(const ApacReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PREMIUM.SURCHARGEBYROUTE", 0.85);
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

double ApacReinsurancePremiumRater::rateReserveByRoute(const ApacReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PREMIUM.RESERVEBYROUTE", 1.00);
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

double ApacReinsurancePremiumRater::rateLoadingForPeril(const ApacReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PREMIUM.LOADINGFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsurancePremiumRater::rateDiscountByClass(const ApacReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PREMIUM.DISCOUNTBYCLASS", 0.85);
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

double ApacReinsurancePremiumRater::rateReserveForPeril(const ApacReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PREMIUM.RESERVEFORPERIL", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsurancePremiumRater::rateExcess(const ApacReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PREMIUM.EXCESS", 1.25);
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

double ApacReinsurancePremiumRater::rateLevyByRoute(const ApacReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PREMIUM.LEVYBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsurancePremiumRater::rateBrokerageForTerm(const ApacReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_PREMIUM.BROKERAGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
