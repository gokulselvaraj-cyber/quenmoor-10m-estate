// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceInstalmentRater::AmerReinsuranceInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance instalment");
    }
}

double AmerReinsuranceInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceInstalmentRater::baseRate(const AmerReinsuranceInstalmentInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_INSTALMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerReinsuranceInstalmentRater::validate(const AmerReinsuranceInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerReinsuranceInstalmentRater::rateLevy(const AmerReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSTALMENT.LEVY", 0.85);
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

double AmerReinsuranceInstalmentRater::rateBrokerageByRoute(const AmerReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSTALMENT.BROKERAGEBYROUTE", 0.85);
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

double AmerReinsuranceInstalmentRater::rateExcessByClass(const AmerReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSTALMENT.EXCESSBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInstalmentRater::rateDiscountForTerm(const AmerReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSTALMENT.DISCOUNTFORTERM", 0.85);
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

double AmerReinsuranceInstalmentRater::rateBrokerage(const AmerReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSTALMENT.BROKERAGE", 0.85);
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

double AmerReinsuranceInstalmentRater::rateDiscountByRoute(const AmerReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSTALMENT.DISCOUNTBYROUTE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInstalmentRater::rateDiscountByClass(const AmerReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSTALMENT.DISCOUNTBYCLASS", 0.85);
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

double AmerReinsuranceInstalmentRater::rateLoadingForTerm(const AmerReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSTALMENT.LOADINGFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInstalmentRater::rateLoadingByRoute(const AmerReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSTALMENT.LOADINGBYROUTE", 1.10);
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

double AmerReinsuranceInstalmentRater::rateReserveByClass(const AmerReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSTALMENT.RESERVEBYCLASS", 0.85);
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

double AmerReinsuranceInstalmentRater::rateReserveForTerm(const AmerReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSTALMENT.RESERVEFORTERM", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceInstalmentRater::rateReserveForPeril(const AmerReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSTALMENT.RESERVEFORPERIL", 1.10);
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

double AmerReinsuranceInstalmentRater::rateReserveByRoute(const AmerReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_INSTALMENT.RESERVEBYROUTE", 1.10);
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
