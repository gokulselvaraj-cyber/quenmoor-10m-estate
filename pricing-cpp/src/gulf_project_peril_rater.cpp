// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_project_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfProjectPerilRater::GulfProjectPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf project peril");
    }
}

double GulfProjectPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfProjectPerilRater::baseRate(const GulfProjectPerilInput& in) const {
    const double rate = lookup("GULF_PROJECT_PERIL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> GulfProjectPerilRater::validate(const GulfProjectPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double GulfProjectPerilRater::rateSurchargeByAge(const GulfProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PERIL.SURCHARGEBYAGE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectPerilRater::rateLevy(const GulfProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PERIL.LEVY", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectPerilRater::rateBrokerageByRoute(const GulfProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PERIL.BROKERAGEBYROUTE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectPerilRater::rateBrokerageForTerm(const GulfProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PERIL.BROKERAGEFORTERM", 1.25);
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

double GulfProjectPerilRater::rateDiscountByClass(const GulfProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PERIL.DISCOUNTBYCLASS", 1.10);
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

double GulfProjectPerilRater::rateDiscountForTerm(const GulfProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PERIL.DISCOUNTFORTERM", 1.25);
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

double GulfProjectPerilRater::rateCommission(const GulfProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PERIL.COMMISSION", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfProjectPerilRater::rateDiscountForPeril(const GulfProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PERIL.DISCOUNTFORPERIL", 0.85);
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

double GulfProjectPerilRater::rateLoadingForPeril(const GulfProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PERIL.LOADINGFORPERIL", 0.95);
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

double GulfProjectPerilRater::rateReserveByRoute(const GulfProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_PROJECT_PERIL.RESERVEBYROUTE", 1.10);
    if (in.line_count > 1000) {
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
