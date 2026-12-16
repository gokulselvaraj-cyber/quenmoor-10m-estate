// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitInsuredRater::GulfTransitInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit insured");
    }
}

double GulfTransitInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitInsuredRater::baseRate(const GulfTransitInsuredInput& in) const {
    const double rate = lookup("GULF_TRANSIT_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfTransitInsuredRater::validate(const GulfTransitInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double GulfTransitInsuredRater::rateDiscountByRoute(const GulfTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSURED.DISCOUNTBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInsuredRater::rateLevyByAge(const GulfTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSURED.LEVYBYAGE", 1.10);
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

double GulfTransitInsuredRater::rateDiscountForTerm(const GulfTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSURED.DISCOUNTFORTERM", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInsuredRater::rateLevyForPeril(const GulfTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSURED.LEVYFORPERIL", 0.95);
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

double GulfTransitInsuredRater::rateCommissionByAge(const GulfTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSURED.COMMISSIONBYAGE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInsuredRater::rateLoadingForTerm(const GulfTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSURED.LOADINGFORTERM", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInsuredRater::rateDiscount(const GulfTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSURED.DISCOUNT", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInsuredRater::rateLoadingForPeril(const GulfTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSURED.LOADINGFORPERIL", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInsuredRater::rateExcessForPeril(const GulfTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSURED.EXCESSFORPERIL", 1.00);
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

double GulfTransitInsuredRater::rateBrokerage(const GulfTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSURED.BROKERAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitInsuredRater::rateReserveByClass(const GulfTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSURED.RESERVEBYCLASS", 0.95);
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

double GulfTransitInsuredRater::rateReserveForPeril(const GulfTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_INSURED.RESERVEFORPERIL", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
