// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandSalvageRater::ApacInlandSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland salvage");
    }
}

double ApacInlandSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandSalvageRater::baseRate(const ApacInlandSalvageInput& in) const {
    const double rate = lookup("APAC_INLAND_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacInlandSalvageRater::validate(const ApacInlandSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacInlandSalvageRater::rateLoadingByRoute(const ApacInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SALVAGE.LOADINGBYROUTE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandSalvageRater::rateDiscountForTerm(const ApacInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SALVAGE.DISCOUNTFORTERM", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandSalvageRater::rateCommissionForPeril(const ApacInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SALVAGE.COMMISSIONFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandSalvageRater::rateReserveForTerm(const ApacInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SALVAGE.RESERVEFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandSalvageRater::rateBrokerage(const ApacInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SALVAGE.BROKERAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandSalvageRater::rateReserveByClass(const ApacInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SALVAGE.RESERVEBYCLASS", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandSalvageRater::rateBrokerageForTerm(const ApacInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SALVAGE.BROKERAGEFORTERM", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandSalvageRater::rateExcessForTerm(const ApacInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_SALVAGE.EXCESSFORTERM", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
