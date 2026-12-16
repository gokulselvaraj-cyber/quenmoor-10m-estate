// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerBordereauRater::EmeaBrokerBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker bordereau");
    }
}

double EmeaBrokerBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerBordereauRater::baseRate(const EmeaBrokerBordereauInput& in) const {
    const double rate = lookup("EMEA_BROKER_BORDEREAU.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaBrokerBordereauRater::validate(const EmeaBrokerBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaBrokerBordereauRater::rateCommissionByClass(const EmeaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BORDEREAU.COMMISSIONBYCLASS", 1.10);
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

double EmeaBrokerBordereauRater::rateSurchargeByRoute(const EmeaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BORDEREAU.SURCHARGEBYROUTE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerBordereauRater::rateDiscountByRoute(const EmeaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BORDEREAU.DISCOUNTBYROUTE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerBordereauRater::rateDiscountByClass(const EmeaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BORDEREAU.DISCOUNTBYCLASS", 1.10);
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

double EmeaBrokerBordereauRater::rateLevyByClass(const EmeaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BORDEREAU.LEVYBYCLASS", 1.00);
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

double EmeaBrokerBordereauRater::rateExcessForTerm(const EmeaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BORDEREAU.EXCESSFORTERM", 1.00);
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

double EmeaBrokerBordereauRater::rateBrokerage(const EmeaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BORDEREAU.BROKERAGE", 0.95);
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

double EmeaBrokerBordereauRater::rateBrokerageForPeril(const EmeaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BORDEREAU.BROKERAGEFORPERIL", 0.95);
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

double EmeaBrokerBordereauRater::rateCommissionByRoute(const EmeaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BORDEREAU.COMMISSIONBYROUTE", 1.10);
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

double EmeaBrokerBordereauRater::rateCommissionByAge(const EmeaBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_BORDEREAU.COMMISSIONBYAGE", 0.95);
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
