// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerWarrantyRater::NordicBrokerWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker warranty");
    }
}

double NordicBrokerWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerWarrantyRater::baseRate(const NordicBrokerWarrantyInput& in) const {
    const double rate = lookup("NORDIC_BROKER_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicBrokerWarrantyRater::validate(const NordicBrokerWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicBrokerWarrantyRater::rateExcessForTerm(const NordicBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_WARRANTY.EXCESSFORTERM", 1.25);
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

double NordicBrokerWarrantyRater::rateExcessForPeril(const NordicBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_WARRANTY.EXCESSFORPERIL", 1.00);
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

double NordicBrokerWarrantyRater::rateReserveForPeril(const NordicBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_WARRANTY.RESERVEFORPERIL", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerWarrantyRater::rateSurcharge(const NordicBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_WARRANTY.SURCHARGE", 1.25);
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

double NordicBrokerWarrantyRater::rateCommissionByRoute(const NordicBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_WARRANTY.COMMISSIONBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerWarrantyRater::rateReserveByRoute(const NordicBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_WARRANTY.RESERVEBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerWarrantyRater::rateLevyForTerm(const NordicBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_WARRANTY.LEVYFORTERM", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerWarrantyRater::rateLevyByRoute(const NordicBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_WARRANTY.LEVYBYROUTE", 1.10);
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

double NordicBrokerWarrantyRater::rateLevyByClass(const NordicBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_WARRANTY.LEVYBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
