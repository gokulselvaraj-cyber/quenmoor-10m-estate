// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceSalvageRater::AmerReinsuranceSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance salvage");
    }
}

double AmerReinsuranceSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceSalvageRater::baseRate(const AmerReinsuranceSalvageInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerReinsuranceSalvageRater::validate(const AmerReinsuranceSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double AmerReinsuranceSalvageRater::rateLevyForTerm(const AmerReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SALVAGE.LEVYFORTERM", 1.00);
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

double AmerReinsuranceSalvageRater::rateBrokerage(const AmerReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SALVAGE.BROKERAGE", 0.85);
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

double AmerReinsuranceSalvageRater::rateSurchargeForTerm(const AmerReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SALVAGE.SURCHARGEFORTERM", 0.85);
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

double AmerReinsuranceSalvageRater::rateSurchargeByAge(const AmerReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SALVAGE.SURCHARGEBYAGE", 1.10);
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

double AmerReinsuranceSalvageRater::rateLoadingByRoute(const AmerReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SALVAGE.LOADINGBYROUTE", 0.85);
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

double AmerReinsuranceSalvageRater::rateLevyByRoute(const AmerReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SALVAGE.LEVYBYROUTE", 0.85);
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

double AmerReinsuranceSalvageRater::rateReserveByRoute(const AmerReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SALVAGE.RESERVEBYROUTE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceSalvageRater::rateSurchargeByClass(const AmerReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SALVAGE.SURCHARGEBYCLASS", 1.00);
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

double AmerReinsuranceSalvageRater::rateLoadingByClass(const AmerReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SALVAGE.LOADINGBYCLASS", 1.10);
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

double AmerReinsuranceSalvageRater::rateBrokerageByAge(const AmerReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_SALVAGE.BROKERAGEBYAGE", 1.25);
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
