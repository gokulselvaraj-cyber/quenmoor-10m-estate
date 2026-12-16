// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineRenewalRater::IberiaMarineRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine renewal");
    }
}

double IberiaMarineRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineRenewalRater::baseRate(const IberiaMarineRenewalInput& in) const {
    const double rate = lookup("IBERIA_MARINE_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaMarineRenewalRater::validate(const IberiaMarineRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double IberiaMarineRenewalRater::rateSurchargeForPeril(const IberiaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RENEWAL.SURCHARGEFORPERIL", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRenewalRater::rateSurchargeByAge(const IberiaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RENEWAL.SURCHARGEBYAGE", 0.95);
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

double IberiaMarineRenewalRater::rateLevyForPeril(const IberiaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RENEWAL.LEVYFORPERIL", 0.85);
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

double IberiaMarineRenewalRater::rateCommissionForPeril(const IberiaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RENEWAL.COMMISSIONFORPERIL", 0.95);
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

double IberiaMarineRenewalRater::rateDiscountByRoute(const IberiaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RENEWAL.DISCOUNTBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRenewalRater::rateLoadingForPeril(const IberiaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RENEWAL.LOADINGFORPERIL", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRenewalRater::rateReserveByRoute(const IberiaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RENEWAL.RESERVEBYROUTE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRenewalRater::rateLoadingByRoute(const IberiaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RENEWAL.LOADINGBYROUTE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRenewalRater::rateBrokerageByClass(const IberiaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RENEWAL.BROKERAGEBYCLASS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRenewalRater::rateLoadingForTerm(const IberiaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RENEWAL.LOADINGFORTERM", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRenewalRater::rateSurchargeByClass(const IberiaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RENEWAL.SURCHARGEBYCLASS", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRenewalRater::rateLevyByClass(const IberiaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RENEWAL.LEVYBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineRenewalRater::rateSurcharge(const IberiaMarineRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_RENEWAL.SURCHARGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
