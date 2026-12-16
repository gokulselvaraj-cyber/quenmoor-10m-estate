// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitSalvageRater::IberiaTransitSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit salvage");
    }
}

double IberiaTransitSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitSalvageRater::baseRate(const IberiaTransitSalvageInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaTransitSalvageRater::validate(const IberiaTransitSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double IberiaTransitSalvageRater::rateLevyByClass(const IberiaTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SALVAGE.LEVYBYCLASS", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitSalvageRater::rateExcessByClass(const IberiaTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SALVAGE.EXCESSBYCLASS", 1.10);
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

double IberiaTransitSalvageRater::rateLevyByAge(const IberiaTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SALVAGE.LEVYBYAGE", 1.00);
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

double IberiaTransitSalvageRater::rateReserveByRoute(const IberiaTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SALVAGE.RESERVEBYROUTE", 1.25);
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

double IberiaTransitSalvageRater::rateBrokerageByAge(const IberiaTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SALVAGE.BROKERAGEBYAGE", 0.95);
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

double IberiaTransitSalvageRater::rateSurchargeForTerm(const IberiaTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SALVAGE.SURCHARGEFORTERM", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitSalvageRater::rateCommissionByRoute(const IberiaTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SALVAGE.COMMISSIONBYROUTE", 0.85);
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

double IberiaTransitSalvageRater::rateLoadingForPeril(const IberiaTransitSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_SALVAGE.LOADINGFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
