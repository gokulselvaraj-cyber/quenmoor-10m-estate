// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStoragePortRater::ApacStoragePortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage port");
    }
}

double ApacStoragePortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStoragePortRater::baseRate(const ApacStoragePortInput& in) const {
    const double rate = lookup("APAC_STORAGE_PORT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacStoragePortRater::validate(const ApacStoragePortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacStoragePortRater::rateReserveForTerm(const ApacStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PORT.RESERVEFORTERM", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePortRater::rateLoadingForPeril(const ApacStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PORT.LOADINGFORPERIL", 1.00);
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

double ApacStoragePortRater::rateLevyByRoute(const ApacStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PORT.LEVYBYROUTE", 0.95);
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

double ApacStoragePortRater::rateCommissionForPeril(const ApacStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PORT.COMMISSIONFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePortRater::rateExcessByClass(const ApacStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PORT.EXCESSBYCLASS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePortRater::rateDiscountByAge(const ApacStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PORT.DISCOUNTBYAGE", 1.10);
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

double ApacStoragePortRater::rateLoadingByAge(const ApacStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PORT.LOADINGBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePortRater::rateBrokerageForPeril(const ApacStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PORT.BROKERAGEFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePortRater::rateLoadingByClass(const ApacStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PORT.LOADINGBYCLASS", 1.25);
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

double ApacStoragePortRater::rateLevyByAge(const ApacStoragePortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PORT.LEVYBYAGE", 1.00);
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

}  // namespace qnm::pricing
