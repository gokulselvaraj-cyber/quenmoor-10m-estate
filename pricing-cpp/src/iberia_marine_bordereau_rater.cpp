// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineBordereauRater::IberiaMarineBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine bordereau");
    }
}

double IberiaMarineBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineBordereauRater::baseRate(const IberiaMarineBordereauInput& in) const {
    const double rate = lookup("IBERIA_MARINE_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaMarineBordereauRater::validate(const IberiaMarineBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaMarineBordereauRater::rateLevyForPeril(const IberiaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BORDEREAU.LEVYFORPERIL", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineBordereauRater::rateExcessForTerm(const IberiaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BORDEREAU.EXCESSFORTERM", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineBordereauRater::rateExcessForPeril(const IberiaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BORDEREAU.EXCESSFORPERIL", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineBordereauRater::rateBrokerageByRoute(const IberiaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BORDEREAU.BROKERAGEBYROUTE", 1.25);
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

double IberiaMarineBordereauRater::rateDiscountForTerm(const IberiaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BORDEREAU.DISCOUNTFORTERM", 1.00);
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

double IberiaMarineBordereauRater::rateReserve(const IberiaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BORDEREAU.RESERVE", 0.95);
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

double IberiaMarineBordereauRater::rateLoadingByAge(const IberiaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BORDEREAU.LOADINGBYAGE", 0.85);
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

double IberiaMarineBordereauRater::rateExcessByClass(const IberiaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BORDEREAU.EXCESSBYCLASS", 0.95);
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

double IberiaMarineBordereauRater::rateSurchargeByClass(const IberiaMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_BORDEREAU.SURCHARGEBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
