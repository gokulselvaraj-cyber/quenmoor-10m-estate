// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_offshore_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaOffshoreCarrierRater::IberiaOffshoreCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia offshore carrier");
    }
}

double IberiaOffshoreCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaOffshoreCarrierRater::baseRate(const IberiaOffshoreCarrierInput& in) const {
    const double rate = lookup("IBERIA_OFFSHORE_CARRIER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaOffshoreCarrierRater::validate(const IberiaOffshoreCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double IberiaOffshoreCarrierRater::rateCommissionByRoute(const IberiaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CARRIER.COMMISSIONBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreCarrierRater::rateDiscountByRoute(const IberiaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CARRIER.DISCOUNTBYROUTE", 1.00);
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

double IberiaOffshoreCarrierRater::rateBrokerageForTerm(const IberiaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CARRIER.BROKERAGEFORTERM", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreCarrierRater::rateDiscount(const IberiaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CARRIER.DISCOUNT", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreCarrierRater::rateLevyForTerm(const IberiaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CARRIER.LEVYFORTERM", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreCarrierRater::rateReserve(const IberiaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CARRIER.RESERVE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreCarrierRater::rateDiscountForPeril(const IberiaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CARRIER.DISCOUNTFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreCarrierRater::rateSurchargeForTerm(const IberiaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CARRIER.SURCHARGEFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreCarrierRater::rateCommissionByAge(const IberiaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CARRIER.COMMISSIONBYAGE", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreCarrierRater::rateCommissionForPeril(const IberiaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CARRIER.COMMISSIONFORPERIL", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaOffshoreCarrierRater::rateLoadingByClass(const IberiaOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_OFFSHORE_CARRIER.LOADINGBYCLASS", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
