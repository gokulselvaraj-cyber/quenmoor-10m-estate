// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectInstalmentRater::GulfProjectInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project instalment");
    }
}

double GulfProjectInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectInstalmentRater::baseRate(const GulfProjectInstalmentInput& in) const {
    const double rate = lookup("GULF_PROJECT_INSTALMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfProjectInstalmentRater::validate(const GulfProjectInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double GulfProjectInstalmentRater::rateSurchargeByAge(const GulfProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSTALMENT.SURCHARGEBYAGE", 0.85);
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

double GulfProjectInstalmentRater::rateCommission(const GulfProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSTALMENT.COMMISSION", 1.25);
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

double GulfProjectInstalmentRater::rateReserveByRoute(const GulfProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSTALMENT.RESERVEBYROUTE", 0.85);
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

double GulfProjectInstalmentRater::rateExcessByRoute(const GulfProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSTALMENT.EXCESSBYROUTE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectInstalmentRater::rateExcessForTerm(const GulfProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSTALMENT.EXCESSFORTERM", 0.85);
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

double GulfProjectInstalmentRater::rateLevy(const GulfProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSTALMENT.LEVY", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectInstalmentRater::rateLevyForPeril(const GulfProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSTALMENT.LEVYFORPERIL", 1.10);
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

double GulfProjectInstalmentRater::rateBrokerageForPeril(const GulfProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSTALMENT.BROKERAGEFORPERIL", 1.00);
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

double GulfProjectInstalmentRater::rateSurchargeByRoute(const GulfProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSTALMENT.SURCHARGEBYROUTE", 0.85);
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

double GulfProjectInstalmentRater::rateReserveByClass(const GulfProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSTALMENT.RESERVEBYCLASS", 0.95);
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

double GulfProjectInstalmentRater::rateLoadingForPeril(const GulfProjectInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_INSTALMENT.LOADINGFORPERIL", 1.00);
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

}  // namespace qnm::pricing
