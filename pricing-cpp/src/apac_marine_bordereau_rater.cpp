// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineBordereauRater::ApacMarineBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine bordereau");
    }
}

double ApacMarineBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineBordereauRater::baseRate(const ApacMarineBordereauInput& in) const {
    const double rate = lookup("APAC_MARINE_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacMarineBordereauRater::validate(const ApacMarineBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacMarineBordereauRater::rateDiscountForTerm(const ApacMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BORDEREAU.DISCOUNTFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineBordereauRater::rateLoadingForTerm(const ApacMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BORDEREAU.LOADINGFORTERM", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineBordereauRater::rateLevyByClass(const ApacMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BORDEREAU.LEVYBYCLASS", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineBordereauRater::rateCommissionForPeril(const ApacMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BORDEREAU.COMMISSIONFORPERIL", 0.95);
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

double ApacMarineBordereauRater::rateBrokerageByClass(const ApacMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BORDEREAU.BROKERAGEBYCLASS", 0.95);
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

double ApacMarineBordereauRater::rateDiscountByAge(const ApacMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BORDEREAU.DISCOUNTBYAGE", 0.95);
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

double ApacMarineBordereauRater::rateLoadingByAge(const ApacMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BORDEREAU.LOADINGBYAGE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineBordereauRater::rateCommissionByAge(const ApacMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BORDEREAU.COMMISSIONBYAGE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineBordereauRater::rateBrokerageByRoute(const ApacMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BORDEREAU.BROKERAGEBYROUTE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineBordereauRater::rateReserveForTerm(const ApacMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BORDEREAU.RESERVEFORTERM", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineBordereauRater::rateCommission(const ApacMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BORDEREAU.COMMISSION", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineBordereauRater::rateLoadingByClass(const ApacMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BORDEREAU.LOADINGBYCLASS", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineBordereauRater::rateLevy(const ApacMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BORDEREAU.LEVY", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacMarineBordereauRater::rateExcessForTerm(const ApacMarineBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_BORDEREAU.EXCESSFORTERM", 1.25);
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
