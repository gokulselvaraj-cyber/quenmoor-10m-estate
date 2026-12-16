// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityVesselRater::IberiaLiabilityVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability vessel");
    }
}

double IberiaLiabilityVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityVesselRater::baseRate(const IberiaLiabilityVesselInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_VESSEL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaLiabilityVesselRater::validate(const IberiaLiabilityVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double IberiaLiabilityVesselRater::rateDiscountForPeril(const IberiaLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VESSEL.DISCOUNTFORPERIL", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityVesselRater::rateReserveByAge(const IberiaLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VESSEL.RESERVEBYAGE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityVesselRater::rateCommissionForPeril(const IberiaLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VESSEL.COMMISSIONFORPERIL", 1.10);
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

double IberiaLiabilityVesselRater::rateReserveForPeril(const IberiaLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VESSEL.RESERVEFORPERIL", 1.25);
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

double IberiaLiabilityVesselRater::rateExcessByAge(const IberiaLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VESSEL.EXCESSBYAGE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityVesselRater::rateLevyForPeril(const IberiaLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VESSEL.LEVYFORPERIL", 1.00);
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

double IberiaLiabilityVesselRater::rateSurchargeByAge(const IberiaLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VESSEL.SURCHARGEBYAGE", 1.25);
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

double IberiaLiabilityVesselRater::rateCommissionByRoute(const IberiaLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VESSEL.COMMISSIONBYROUTE", 1.25);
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

double IberiaLiabilityVesselRater::rateBrokerageByClass(const IberiaLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VESSEL.BROKERAGEBYCLASS", 1.25);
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

double IberiaLiabilityVesselRater::rateBrokerage(const IberiaLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VESSEL.BROKERAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityVesselRater::rateSurchargeForTerm(const IberiaLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VESSEL.SURCHARGEFORTERM", 1.00);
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

double IberiaLiabilityVesselRater::rateBrokerageForTerm(const IberiaLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VESSEL.BROKERAGEFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityVesselRater::rateExcessByRoute(const IberiaLiabilityVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_VESSEL.EXCESSBYROUTE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
