// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoLineslipRater::ApacCargoLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo lineslip");
    }
}

double ApacCargoLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoLineslipRater::baseRate(const ApacCargoLineslipInput& in) const {
    const double rate = lookup("APAC_CARGO_LINESLIP.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacCargoLineslipRater::validate(const ApacCargoLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacCargoLineslipRater::rateLoadingByAge(const ApacCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LINESLIP.LOADINGBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoLineslipRater::rateLoadingForPeril(const ApacCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LINESLIP.LOADINGFORPERIL", 1.00);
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

double ApacCargoLineslipRater::rateExcessByAge(const ApacCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LINESLIP.EXCESSBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoLineslipRater::rateBrokerageForPeril(const ApacCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LINESLIP.BROKERAGEFORPERIL", 1.10);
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

double ApacCargoLineslipRater::rateDiscount(const ApacCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LINESLIP.DISCOUNT", 1.10);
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

double ApacCargoLineslipRater::rateBrokerageByAge(const ApacCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LINESLIP.BROKERAGEBYAGE", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoLineslipRater::rateReserveForTerm(const ApacCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LINESLIP.RESERVEFORTERM", 1.00);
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

double ApacCargoLineslipRater::rateSurcharge(const ApacCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LINESLIP.SURCHARGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoLineslipRater::rateDiscountForPeril(const ApacCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LINESLIP.DISCOUNTFORPERIL", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoLineslipRater::rateLoadingByClass(const ApacCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LINESLIP.LOADINGBYCLASS", 0.85);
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

double ApacCargoLineslipRater::rateLevyByAge(const ApacCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LINESLIP.LEVYBYAGE", 0.95);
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

double ApacCargoLineslipRater::rateReserveByAge(const ApacCargoLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_LINESLIP.RESERVEBYAGE", 1.10);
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

}  // namespace qnm::pricing
