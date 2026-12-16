// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageCarrierRater::AmerStorageCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage carrier");
    }
}

double AmerStorageCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageCarrierRater::baseRate(const AmerStorageCarrierInput& in) const {
    const double rate = lookup("AMER_STORAGE_CARRIER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerStorageCarrierRater::validate(const AmerStorageCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerStorageCarrierRater::rateExcessByRoute(const AmerStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CARRIER.EXCESSBYROUTE", 1.25);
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

double AmerStorageCarrierRater::rateDiscountForPeril(const AmerStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CARRIER.DISCOUNTFORPERIL", 0.85);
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

double AmerStorageCarrierRater::rateDiscountByAge(const AmerStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CARRIER.DISCOUNTBYAGE", 1.25);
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

double AmerStorageCarrierRater::rateBrokerageForPeril(const AmerStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CARRIER.BROKERAGEFORPERIL", 1.25);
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

double AmerStorageCarrierRater::rateSurchargeForPeril(const AmerStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CARRIER.SURCHARGEFORPERIL", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCarrierRater::rateLoadingForPeril(const AmerStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CARRIER.LOADINGFORPERIL", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCarrierRater::rateSurchargeForTerm(const AmerStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CARRIER.SURCHARGEFORTERM", 1.25);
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

double AmerStorageCarrierRater::rateExcess(const AmerStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CARRIER.EXCESS", 0.95);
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

double AmerStorageCarrierRater::rateReserveByClass(const AmerStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CARRIER.RESERVEBYCLASS", 0.85);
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

double AmerStorageCarrierRater::rateReserveByAge(const AmerStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CARRIER.RESERVEBYAGE", 1.00);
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

double AmerStorageCarrierRater::rateExcessForTerm(const AmerStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CARRIER.EXCESSFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCarrierRater::rateLevyByRoute(const AmerStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CARRIER.LEVYBYROUTE", 0.95);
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

double AmerStorageCarrierRater::rateLevyByClass(const AmerStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CARRIER.LEVYBYCLASS", 1.00);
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

double AmerStorageCarrierRater::rateSurcharge(const AmerStorageCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_CARRIER.SURCHARGE", 1.00);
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

}  // namespace qnm::pricing
