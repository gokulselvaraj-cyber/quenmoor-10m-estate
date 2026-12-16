// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandVoyageRater::InlandVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland voyage");
    }
}

double InlandVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandVoyageRater::baseRate(const InlandVoyageInput& in) const {
    const double rate = lookup("INLAND_VOYAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> InlandVoyageRater::validate(const InlandVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double InlandVoyageRater::rateSurchargeByRoute(const InlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VOYAGE.SURCHARGEBYROUTE", 1.10);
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

double InlandVoyageRater::rateBrokerageByClass(const InlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VOYAGE.BROKERAGEBYCLASS", 0.85);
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

double InlandVoyageRater::rateBrokerageByRoute(const InlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VOYAGE.BROKERAGEBYROUTE", 1.25);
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

double InlandVoyageRater::rateDiscountByClass(const InlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VOYAGE.DISCOUNTBYCLASS", 1.10);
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

double InlandVoyageRater::rateBrokerageForPeril(const InlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VOYAGE.BROKERAGEFORPERIL", 0.85);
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

double InlandVoyageRater::rateSurchargeByClass(const InlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VOYAGE.SURCHARGEBYCLASS", 1.00);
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

double InlandVoyageRater::rateLoadingByClass(const InlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VOYAGE.LOADINGBYCLASS", 0.95);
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

double InlandVoyageRater::rateSurchargeForTerm(const InlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VOYAGE.SURCHARGEFORTERM", 1.00);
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

double InlandVoyageRater::rateDiscountForPeril(const InlandVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_VOYAGE.DISCOUNTFORPERIL", 1.10);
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

}  // namespace qnm::pricing
