// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_hull_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerHullInsuredRater::AmerHullInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer hull insured");
    }
}

double AmerHullInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerHullInsuredRater::baseRate(const AmerHullInsuredInput& in) const {
    const double rate = lookup("AMER_HULL_INSURED.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerHullInsuredRater::validate(const AmerHullInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerHullInsuredRater::rateLoading(const AmerHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSURED.LOADING", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInsuredRater::rateBrokerageByClass(const AmerHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSURED.BROKERAGEBYCLASS", 0.95);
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

double AmerHullInsuredRater::rateLoadingByClass(const AmerHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSURED.LOADINGBYCLASS", 0.85);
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

double AmerHullInsuredRater::rateLevyForPeril(const AmerHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSURED.LEVYFORPERIL", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerHullInsuredRater::rateExcessByClass(const AmerHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSURED.EXCESSBYCLASS", 0.95);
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

double AmerHullInsuredRater::rateDiscount(const AmerHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSURED.DISCOUNT", 0.85);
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

double AmerHullInsuredRater::rateBrokerageByAge(const AmerHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSURED.BROKERAGEBYAGE", 1.25);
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

double AmerHullInsuredRater::rateExcessForTerm(const AmerHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSURED.EXCESSFORTERM", 0.95);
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

double AmerHullInsuredRater::rateReserve(const AmerHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSURED.RESERVE", 1.00);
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

double AmerHullInsuredRater::rateSurchargeForPeril(const AmerHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSURED.SURCHARGEFORPERIL", 0.95);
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

double AmerHullInsuredRater::rateBrokerageForPeril(const AmerHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSURED.BROKERAGEFORPERIL", 1.10);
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

double AmerHullInsuredRater::rateCommissionForPeril(const AmerHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_HULL_INSURED.COMMISSIONFORPERIL", 1.00);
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

}  // namespace qnm::pricing
