// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceInsuredRater::GulfReinsuranceInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance insured");
    }
}

double GulfReinsuranceInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceInsuredRater::baseRate(const GulfReinsuranceInsuredInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_INSURED.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> GulfReinsuranceInsuredRater::validate(const GulfReinsuranceInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfReinsuranceInsuredRater::rateLevyByRoute(const GulfReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INSURED.LEVYBYROUTE", 1.00);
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

double GulfReinsuranceInsuredRater::rateLoadingByAge(const GulfReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INSURED.LOADINGBYAGE", 1.25);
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

double GulfReinsuranceInsuredRater::rateReserveByClass(const GulfReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INSURED.RESERVEBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceInsuredRater::rateReserve(const GulfReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INSURED.RESERVE", 0.95);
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

double GulfReinsuranceInsuredRater::rateSurchargeByClass(const GulfReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INSURED.SURCHARGEBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceInsuredRater::rateLoading(const GulfReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INSURED.LOADING", 1.00);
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

double GulfReinsuranceInsuredRater::rateDiscountForPeril(const GulfReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INSURED.DISCOUNTFORPERIL", 0.85);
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

double GulfReinsuranceInsuredRater::rateBrokerageForPeril(const GulfReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INSURED.BROKERAGEFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceInsuredRater::rateReserveForTerm(const GulfReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INSURED.RESERVEFORTERM", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceInsuredRater::rateExcessByClass(const GulfReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INSURED.EXCESSBYCLASS", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceInsuredRater::rateBrokerageByAge(const GulfReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INSURED.BROKERAGEBYAGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceInsuredRater::rateCommission(const GulfReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INSURED.COMMISSION", 0.85);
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

double GulfReinsuranceInsuredRater::rateReserveByAge(const GulfReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INSURED.RESERVEBYAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceInsuredRater::rateExcess(const GulfReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_INSURED.EXCESS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
