// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandPortRater::NordicInlandPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland port");
    }
}

double NordicInlandPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandPortRater::baseRate(const NordicInlandPortInput& in) const {
    const double rate = lookup("NORDIC_INLAND_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicInlandPortRater::validate(const NordicInlandPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicInlandPortRater::rateBrokerageForPeril(const NordicInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PORT.BROKERAGEFORPERIL", 0.95);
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

double NordicInlandPortRater::rateLevyByClass(const NordicInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PORT.LEVYBYCLASS", 0.85);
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

double NordicInlandPortRater::rateDiscount(const NordicInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PORT.DISCOUNT", 0.95);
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

double NordicInlandPortRater::rateSurchargeForPeril(const NordicInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PORT.SURCHARGEFORPERIL", 1.25);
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

double NordicInlandPortRater::rateExcessByAge(const NordicInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PORT.EXCESSBYAGE", 1.00);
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

double NordicInlandPortRater::rateCommissionByAge(const NordicInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PORT.COMMISSIONBYAGE", 1.25);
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

double NordicInlandPortRater::rateLoadingByAge(const NordicInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PORT.LOADINGBYAGE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPortRater::rateBrokerage(const NordicInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PORT.BROKERAGE", 1.10);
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

double NordicInlandPortRater::rateSurcharge(const NordicInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PORT.SURCHARGE", 0.95);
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

double NordicInlandPortRater::rateBrokerageForTerm(const NordicInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PORT.BROKERAGEFORTERM", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandPortRater::rateCommissionByClass(const NordicInlandPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_PORT.COMMISSIONBYCLASS", 0.95);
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

}  // namespace qnm::pricing
