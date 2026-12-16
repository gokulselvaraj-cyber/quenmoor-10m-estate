// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityPremiumRater::IberiaLiabilityPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability premium");
    }
}

double IberiaLiabilityPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityPremiumRater::baseRate(const IberiaLiabilityPremiumInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaLiabilityPremiumRater::validate(const IberiaLiabilityPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaLiabilityPremiumRater::rateLevyByRoute(const IberiaLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PREMIUM.LEVYBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPremiumRater::rateReserveByClass(const IberiaLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PREMIUM.RESERVEBYCLASS", 0.85);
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

double IberiaLiabilityPremiumRater::rateSurchargeForTerm(const IberiaLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PREMIUM.SURCHARGEFORTERM", 0.95);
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

double IberiaLiabilityPremiumRater::rateCommissionByRoute(const IberiaLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PREMIUM.COMMISSIONBYROUTE", 1.25);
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

double IberiaLiabilityPremiumRater::rateLevyForPeril(const IberiaLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PREMIUM.LEVYFORPERIL", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPremiumRater::rateExcessForTerm(const IberiaLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PREMIUM.EXCESSFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPremiumRater::rateReserve(const IberiaLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PREMIUM.RESERVE", 0.85);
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

double IberiaLiabilityPremiumRater::rateSurcharge(const IberiaLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PREMIUM.SURCHARGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPremiumRater::rateSurchargeByAge(const IberiaLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PREMIUM.SURCHARGEBYAGE", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityPremiumRater::rateLevy(const IberiaLiabilityPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_PREMIUM.LEVY", 1.10);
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

}  // namespace qnm::pricing
