// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerWarrantyRater::IberiaBrokerWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker warranty");
    }
}

double IberiaBrokerWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerWarrantyRater::baseRate(const IberiaBrokerWarrantyInput& in) const {
    const double rate = lookup("IBERIA_BROKER_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaBrokerWarrantyRater::validate(const IberiaBrokerWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaBrokerWarrantyRater::rateLevyByRoute(const IberiaBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_WARRANTY.LEVYBYROUTE", 1.10);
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

double IberiaBrokerWarrantyRater::rateBrokerageByClass(const IberiaBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_WARRANTY.BROKERAGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerWarrantyRater::rateReserveByAge(const IberiaBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_WARRANTY.RESERVEBYAGE", 0.85);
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

double IberiaBrokerWarrantyRater::rateExcess(const IberiaBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_WARRANTY.EXCESS", 1.10);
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

double IberiaBrokerWarrantyRater::rateExcessByClass(const IberiaBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_WARRANTY.EXCESSBYCLASS", 1.25);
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

double IberiaBrokerWarrantyRater::rateDiscountByClass(const IberiaBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_WARRANTY.DISCOUNTBYCLASS", 1.25);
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

double IberiaBrokerWarrantyRater::rateCommissionForTerm(const IberiaBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_WARRANTY.COMMISSIONFORTERM", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerWarrantyRater::rateLoadingByAge(const IberiaBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_WARRANTY.LOADINGBYAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerWarrantyRater::rateLoadingForPeril(const IberiaBrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_WARRANTY.LOADINGFORPERIL", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
