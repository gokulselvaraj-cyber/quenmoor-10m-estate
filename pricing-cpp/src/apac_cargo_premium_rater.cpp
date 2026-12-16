// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoPremiumRater::ApacCargoPremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo premium");
    }
}

double ApacCargoPremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoPremiumRater::baseRate(const ApacCargoPremiumInput& in) const {
    const double rate = lookup("APAC_CARGO_PREMIUM.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacCargoPremiumRater::validate(const ApacCargoPremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacCargoPremiumRater::rateExcessByRoute(const ApacCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PREMIUM.EXCESSBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPremiumRater::rateLevyForPeril(const ApacCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PREMIUM.LEVYFORPERIL", 0.85);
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

double ApacCargoPremiumRater::rateLoadingForTerm(const ApacCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PREMIUM.LOADINGFORTERM", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPremiumRater::rateBrokerageByRoute(const ApacCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PREMIUM.BROKERAGEBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPremiumRater::rateSurchargeByClass(const ApacCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PREMIUM.SURCHARGEBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoPremiumRater::rateCommissionByAge(const ApacCargoPremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_PREMIUM.COMMISSIONBYAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
