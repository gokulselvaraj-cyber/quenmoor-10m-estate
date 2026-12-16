// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceSalvageRater::ReinsuranceSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance salvage");
    }
}

double ReinsuranceSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceSalvageRater::baseRate(const ReinsuranceSalvageInput& in) const {
    const double rate = lookup("REINSURANCE_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ReinsuranceSalvageRater::validate(const ReinsuranceSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ReinsuranceSalvageRater::rateBrokerage(const ReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SALVAGE.BROKERAGE", 0.95);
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

double ReinsuranceSalvageRater::rateDiscountByClass(const ReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SALVAGE.DISCOUNTBYCLASS", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceSalvageRater::rateCommissionForPeril(const ReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SALVAGE.COMMISSIONFORPERIL", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceSalvageRater::rateDiscountForPeril(const ReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SALVAGE.DISCOUNTFORPERIL", 0.85);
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

double ReinsuranceSalvageRater::rateSurchargeByAge(const ReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SALVAGE.SURCHARGEBYAGE", 1.25);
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

double ReinsuranceSalvageRater::rateExcessByRoute(const ReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SALVAGE.EXCESSBYROUTE", 0.95);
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

}  // namespace qnm::pricing
