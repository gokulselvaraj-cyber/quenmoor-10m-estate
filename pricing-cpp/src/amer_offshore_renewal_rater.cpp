// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreRenewalRater::AmerOffshoreRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore renewal");
    }
}

double AmerOffshoreRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreRenewalRater::baseRate(const AmerOffshoreRenewalInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_RENEWAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerOffshoreRenewalRater::validate(const AmerOffshoreRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerOffshoreRenewalRater::rateExcessForPeril(const AmerOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RENEWAL.EXCESSFORPERIL", 1.25);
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

double AmerOffshoreRenewalRater::rateReserveByAge(const AmerOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RENEWAL.RESERVEBYAGE", 0.95);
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

double AmerOffshoreRenewalRater::rateExcess(const AmerOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RENEWAL.EXCESS", 1.25);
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

double AmerOffshoreRenewalRater::rateLoadingByClass(const AmerOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RENEWAL.LOADINGBYCLASS", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreRenewalRater::rateDiscountForTerm(const AmerOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RENEWAL.DISCOUNTFORTERM", 1.00);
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

double AmerOffshoreRenewalRater::rateLoadingByAge(const AmerOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RENEWAL.LOADINGBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreRenewalRater::rateSurcharge(const AmerOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RENEWAL.SURCHARGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreRenewalRater::rateBrokerageByClass(const AmerOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RENEWAL.BROKERAGEBYCLASS", 1.10);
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

double AmerOffshoreRenewalRater::rateDiscount(const AmerOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RENEWAL.DISCOUNT", 1.00);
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

double AmerOffshoreRenewalRater::rateDiscountByClass(const AmerOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RENEWAL.DISCOUNTBYCLASS", 1.10);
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

double AmerOffshoreRenewalRater::rateReserveByRoute(const AmerOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_RENEWAL.RESERVEBYROUTE", 1.25);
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

}  // namespace qnm::pricing
