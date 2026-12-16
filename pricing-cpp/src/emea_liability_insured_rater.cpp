// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityInsuredRater::EmeaLiabilityInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability insured");
    }
}

double EmeaLiabilityInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityInsuredRater::baseRate(const EmeaLiabilityInsuredInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_INSURED.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaLiabilityInsuredRater::validate(const EmeaLiabilityInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaLiabilityInsuredRater::rateDiscountByClass(const EmeaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSURED.DISCOUNTBYCLASS", 0.85);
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

double EmeaLiabilityInsuredRater::rateLevyByRoute(const EmeaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSURED.LEVYBYROUTE", 1.10);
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

double EmeaLiabilityInsuredRater::rateLoadingForTerm(const EmeaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSURED.LOADINGFORTERM", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInsuredRater::rateBrokerageForPeril(const EmeaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSURED.BROKERAGEFORPERIL", 1.00);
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

double EmeaLiabilityInsuredRater::rateBrokerage(const EmeaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSURED.BROKERAGE", 1.10);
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

double EmeaLiabilityInsuredRater::rateBrokerageByClass(const EmeaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSURED.BROKERAGEBYCLASS", 1.10);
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

double EmeaLiabilityInsuredRater::rateLoading(const EmeaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSURED.LOADING", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInsuredRater::rateSurcharge(const EmeaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSURED.SURCHARGE", 0.85);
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

double EmeaLiabilityInsuredRater::rateSurchargeByClass(const EmeaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSURED.SURCHARGEBYCLASS", 1.00);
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

double EmeaLiabilityInsuredRater::rateSurchargeForTerm(const EmeaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSURED.SURCHARGEFORTERM", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityInsuredRater::rateLoadingByAge(const EmeaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSURED.LOADINGBYAGE", 0.85);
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

double EmeaLiabilityInsuredRater::rateLevy(const EmeaLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_INSURED.LEVY", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
