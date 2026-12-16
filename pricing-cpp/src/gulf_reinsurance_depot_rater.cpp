// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceDepotRater::GulfReinsuranceDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance depot");
    }
}

double GulfReinsuranceDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceDepotRater::baseRate(const GulfReinsuranceDepotInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfReinsuranceDepotRater::validate(const GulfReinsuranceDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double GulfReinsuranceDepotRater::rateDiscountByAge(const GulfReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_DEPOT.DISCOUNTBYAGE", 0.85);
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

double GulfReinsuranceDepotRater::rateBrokerageByRoute(const GulfReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_DEPOT.BROKERAGEBYROUTE", 0.95);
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

double GulfReinsuranceDepotRater::rateSurchargeForPeril(const GulfReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_DEPOT.SURCHARGEFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceDepotRater::rateLoadingByRoute(const GulfReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_DEPOT.LOADINGBYROUTE", 0.95);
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

double GulfReinsuranceDepotRater::rateLevyByRoute(const GulfReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_DEPOT.LEVYBYROUTE", 0.85);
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

double GulfReinsuranceDepotRater::rateExcessByAge(const GulfReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_DEPOT.EXCESSBYAGE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceDepotRater::rateLoadingByAge(const GulfReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_DEPOT.LOADINGBYAGE", 1.00);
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

double GulfReinsuranceDepotRater::rateLevyForPeril(const GulfReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_DEPOT.LEVYFORPERIL", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceDepotRater::rateReserve(const GulfReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_DEPOT.RESERVE", 0.95);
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

}  // namespace qnm::pricing
