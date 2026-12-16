// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_reinsurance_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicReinsuranceWarrantyRater::NordicReinsuranceWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic reinsurance warranty");
    }
}

double NordicReinsuranceWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicReinsuranceWarrantyRater::baseRate(const NordicReinsuranceWarrantyInput& in) const {
    const double rate = lookup("NORDIC_REINSURANCE_WARRANTY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicReinsuranceWarrantyRater::validate(const NordicReinsuranceWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double NordicReinsuranceWarrantyRater::rateExcessByClass(const NordicReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_WARRANTY.EXCESSBYCLASS", 0.95);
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

double NordicReinsuranceWarrantyRater::rateLoadingByAge(const NordicReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_WARRANTY.LOADINGBYAGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceWarrantyRater::rateDiscountByClass(const NordicReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_WARRANTY.DISCOUNTBYCLASS", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceWarrantyRater::rateBrokerageByRoute(const NordicReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_WARRANTY.BROKERAGEBYROUTE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceWarrantyRater::rateBrokerageByAge(const NordicReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_WARRANTY.BROKERAGEBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceWarrantyRater::rateLevyByAge(const NordicReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_WARRANTY.LEVYBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceWarrantyRater::rateDiscountByRoute(const NordicReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_WARRANTY.DISCOUNTBYROUTE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceWarrantyRater::rateLevyForPeril(const NordicReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_WARRANTY.LEVYFORPERIL", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceWarrantyRater::rateLoadingForPeril(const NordicReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_WARRANTY.LOADINGFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceWarrantyRater::rateExcess(const NordicReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_WARRANTY.EXCESS", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
