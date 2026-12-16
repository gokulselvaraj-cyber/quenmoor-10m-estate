// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceDeductibleRater::EmeaReinsuranceDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance deductible");
    }
}

double EmeaReinsuranceDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceDeductibleRater::baseRate(const EmeaReinsuranceDeductibleInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_DEDUCTIBLE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaReinsuranceDeductibleRater::validate(const EmeaReinsuranceDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaReinsuranceDeductibleRater::rateExcessForTerm(const EmeaReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEDUCTIBLE.EXCESSFORTERM", 0.85);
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

double EmeaReinsuranceDeductibleRater::rateBrokerageByAge(const EmeaReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEDUCTIBLE.BROKERAGEBYAGE", 0.95);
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

double EmeaReinsuranceDeductibleRater::rateLevyForPeril(const EmeaReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEDUCTIBLE.LEVYFORPERIL", 0.85);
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

double EmeaReinsuranceDeductibleRater::rateLevyByClass(const EmeaReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEDUCTIBLE.LEVYBYCLASS", 1.25);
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

double EmeaReinsuranceDeductibleRater::rateLoadingByAge(const EmeaReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEDUCTIBLE.LOADINGBYAGE", 1.00);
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

double EmeaReinsuranceDeductibleRater::rateLoadingByRoute(const EmeaReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEDUCTIBLE.LOADINGBYROUTE", 1.25);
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

double EmeaReinsuranceDeductibleRater::rateSurchargeForPeril(const EmeaReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEDUCTIBLE.SURCHARGEFORPERIL", 0.85);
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

double EmeaReinsuranceDeductibleRater::rateLevyByRoute(const EmeaReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEDUCTIBLE.LEVYBYROUTE", 0.95);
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

double EmeaReinsuranceDeductibleRater::rateExcessForPeril(const EmeaReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEDUCTIBLE.EXCESSFORPERIL", 0.95);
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

double EmeaReinsuranceDeductibleRater::rateLoadingByClass(const EmeaReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEDUCTIBLE.LOADINGBYCLASS", 1.10);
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

double EmeaReinsuranceDeductibleRater::rateDiscountByAge(const EmeaReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEDUCTIBLE.DISCOUNTBYAGE", 0.95);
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

double EmeaReinsuranceDeductibleRater::rateSurchargeForTerm(const EmeaReinsuranceDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEDUCTIBLE.SURCHARGEFORTERM", 0.85);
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

}  // namespace qnm::pricing
