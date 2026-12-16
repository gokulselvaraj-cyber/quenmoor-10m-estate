// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceAdjusterRater::AmerReinsuranceAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance adjuster");
    }
}

double AmerReinsuranceAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceAdjusterRater::baseRate(const AmerReinsuranceAdjusterInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_ADJUSTER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerReinsuranceAdjusterRater::validate(const AmerReinsuranceAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double AmerReinsuranceAdjusterRater::rateLevyByAge(const AmerReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ADJUSTER.LEVYBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceAdjusterRater::rateCommissionByRoute(const AmerReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ADJUSTER.COMMISSIONBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceAdjusterRater::rateDiscount(const AmerReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ADJUSTER.DISCOUNT", 1.10);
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

double AmerReinsuranceAdjusterRater::rateExcessByClass(const AmerReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ADJUSTER.EXCESSBYCLASS", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceAdjusterRater::rateExcessForPeril(const AmerReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ADJUSTER.EXCESSFORPERIL", 1.10);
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

double AmerReinsuranceAdjusterRater::rateSurchargeByAge(const AmerReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ADJUSTER.SURCHARGEBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceAdjusterRater::rateReserveForPeril(const AmerReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ADJUSTER.RESERVEFORPERIL", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceAdjusterRater::rateLoadingByClass(const AmerReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ADJUSTER.LOADINGBYCLASS", 1.10);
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

double AmerReinsuranceAdjusterRater::rateBrokerageForTerm(const AmerReinsuranceAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_ADJUSTER.BROKERAGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
