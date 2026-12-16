// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStoragePremiumRater::IberiaStoragePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage premium");
    }
}

double IberiaStoragePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStoragePremiumRater::baseRate(const IberiaStoragePremiumInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> IberiaStoragePremiumRater::validate(const IberiaStoragePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaStoragePremiumRater::rateDiscount(const IberiaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PREMIUM.DISCOUNT", 0.85);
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

double IberiaStoragePremiumRater::rateReserve(const IberiaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PREMIUM.RESERVE", 1.00);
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

double IberiaStoragePremiumRater::rateCommissionForPeril(const IberiaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PREMIUM.COMMISSIONFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStoragePremiumRater::rateLevyByClass(const IberiaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PREMIUM.LEVYBYCLASS", 1.25);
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

double IberiaStoragePremiumRater::rateReserveByRoute(const IberiaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PREMIUM.RESERVEBYROUTE", 1.00);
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

double IberiaStoragePremiumRater::rateLevyForPeril(const IberiaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PREMIUM.LEVYFORPERIL", 1.25);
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

double IberiaStoragePremiumRater::rateExcessByClass(const IberiaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PREMIUM.EXCESSBYCLASS", 1.10);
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

double IberiaStoragePremiumRater::rateBrokerageByClass(const IberiaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PREMIUM.BROKERAGEBYCLASS", 1.00);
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

double IberiaStoragePremiumRater::rateCommission(const IberiaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PREMIUM.COMMISSION", 1.10);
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

double IberiaStoragePremiumRater::rateLoadingForTerm(const IberiaStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_PREMIUM.LOADINGFORTERM", 1.10);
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
