// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceWarrantyRater::AmerReinsuranceWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance warranty");
    }
}

double AmerReinsuranceWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceWarrantyRater::baseRate(const AmerReinsuranceWarrantyInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerReinsuranceWarrantyRater::validate(const AmerReinsuranceWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerReinsuranceWarrantyRater::rateCommissionForPeril(const AmerReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_WARRANTY.COMMISSIONFORPERIL", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceWarrantyRater::rateBrokerageForPeril(const AmerReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_WARRANTY.BROKERAGEFORPERIL", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceWarrantyRater::rateBrokerageByAge(const AmerReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_WARRANTY.BROKERAGEBYAGE", 1.10);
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

double AmerReinsuranceWarrantyRater::rateBrokerageForTerm(const AmerReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_WARRANTY.BROKERAGEFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceWarrantyRater::rateLevyForPeril(const AmerReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_WARRANTY.LEVYFORPERIL", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceWarrantyRater::rateLoadingByRoute(const AmerReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_WARRANTY.LOADINGBYROUTE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
