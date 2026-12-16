// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceSalvageRater::GulfReinsuranceSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance salvage");
    }
}

double GulfReinsuranceSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceSalvageRater::baseRate(const GulfReinsuranceSalvageInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_SALVAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> GulfReinsuranceSalvageRater::validate(const GulfReinsuranceSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double GulfReinsuranceSalvageRater::rateLoadingByAge(const GulfReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SALVAGE.LOADINGBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSalvageRater::rateSurchargeForPeril(const GulfReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SALVAGE.SURCHARGEFORPERIL", 1.10);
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

double GulfReinsuranceSalvageRater::rateCommissionByRoute(const GulfReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SALVAGE.COMMISSIONBYROUTE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSalvageRater::rateCommissionByClass(const GulfReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SALVAGE.COMMISSIONBYCLASS", 1.10);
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

double GulfReinsuranceSalvageRater::rateExcessForTerm(const GulfReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SALVAGE.EXCESSFORTERM", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSalvageRater::rateReserve(const GulfReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SALVAGE.RESERVE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSalvageRater::rateBrokerageForPeril(const GulfReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SALVAGE.BROKERAGEFORPERIL", 1.25);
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

double GulfReinsuranceSalvageRater::rateSurchargeByAge(const GulfReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SALVAGE.SURCHARGEBYAGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSalvageRater::rateSurchargeForTerm(const GulfReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SALVAGE.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSalvageRater::rateBrokerageByClass(const GulfReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SALVAGE.BROKERAGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
