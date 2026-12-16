// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_transit_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerTransitRetrocessionRater::AmerTransitRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer transit retrocession");
    }
}

double AmerTransitRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerTransitRetrocessionRater::baseRate(const AmerTransitRetrocessionInput& in) const {
    const double rate = lookup("AMER_TRANSIT_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerTransitRetrocessionRater::validate(const AmerTransitRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double AmerTransitRetrocessionRater::rateLevyByClass(const AmerTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RETROCESSION.LEVYBYCLASS", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRetrocessionRater::rateSurchargeForPeril(const AmerTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RETROCESSION.SURCHARGEFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRetrocessionRater::rateCommissionForTerm(const AmerTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RETROCESSION.COMMISSIONFORTERM", 0.85);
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

double AmerTransitRetrocessionRater::rateExcessByClass(const AmerTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RETROCESSION.EXCESSBYCLASS", 0.85);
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

double AmerTransitRetrocessionRater::rateLevyForTerm(const AmerTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RETROCESSION.LEVYFORTERM", 1.10);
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

double AmerTransitRetrocessionRater::rateLoadingForTerm(const AmerTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RETROCESSION.LOADINGFORTERM", 0.85);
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

double AmerTransitRetrocessionRater::rateLoading(const AmerTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RETROCESSION.LOADING", 0.95);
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

double AmerTransitRetrocessionRater::rateDiscountForPeril(const AmerTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RETROCESSION.DISCOUNTFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRetrocessionRater::rateExcessForPeril(const AmerTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RETROCESSION.EXCESSFORPERIL", 0.95);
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

double AmerTransitRetrocessionRater::rateLoadingByAge(const AmerTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RETROCESSION.LOADINGBYAGE", 1.00);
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

double AmerTransitRetrocessionRater::rateLevyByRoute(const AmerTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RETROCESSION.LEVYBYROUTE", 1.00);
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

double AmerTransitRetrocessionRater::rateReserveByClass(const AmerTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RETROCESSION.RESERVEBYCLASS", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerTransitRetrocessionRater::rateLoadingForPeril(const AmerTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RETROCESSION.LOADINGFORPERIL", 0.95);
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

double AmerTransitRetrocessionRater::rateLevyForPeril(const AmerTransitRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_TRANSIT_RETROCESSION.LEVYFORPERIL", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
