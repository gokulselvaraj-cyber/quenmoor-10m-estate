// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_coverage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerCoverageRater::EmeaBrokerCoverageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker coverage");
    }
}

double EmeaBrokerCoverageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerCoverageRater::baseRate(const EmeaBrokerCoverageInput& in) const {
    const double rate = lookup("EMEA_BROKER_COVERAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaBrokerCoverageRater::validate(const EmeaBrokerCoverageInput& in) const {
    std::vector<std::string> problems;
    if (in.coverage_no.empty()) problems.emplace_back("coverage no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaBrokerCoverageRater::rateBrokerageForTerm(const EmeaBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COVERAGE.BROKERAGEFORTERM", 0.85);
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

double EmeaBrokerCoverageRater::rateReserveByClass(const EmeaBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COVERAGE.RESERVEBYCLASS", 0.85);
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

double EmeaBrokerCoverageRater::rateSurchargeByAge(const EmeaBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COVERAGE.SURCHARGEBYAGE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCoverageRater::rateLoading(const EmeaBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COVERAGE.LOADING", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCoverageRater::rateBrokerageByAge(const EmeaBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COVERAGE.BROKERAGEBYAGE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCoverageRater::rateLoadingByRoute(const EmeaBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COVERAGE.LOADINGBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCoverageRater::rateSurchargeByRoute(const EmeaBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COVERAGE.SURCHARGEBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCoverageRater::rateSurchargeForTerm(const EmeaBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COVERAGE.SURCHARGEFORTERM", 1.25);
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

double EmeaBrokerCoverageRater::rateDiscountForTerm(const EmeaBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COVERAGE.DISCOUNTFORTERM", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCoverageRater::rateDiscount(const EmeaBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COVERAGE.DISCOUNT", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCoverageRater::rateExcessByRoute(const EmeaBrokerCoverageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_COVERAGE.EXCESSBYROUTE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
