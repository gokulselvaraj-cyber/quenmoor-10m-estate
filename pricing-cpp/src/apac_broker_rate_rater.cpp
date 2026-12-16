// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerRateRater::ApacBrokerRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker rate");
    }
}

double ApacBrokerRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerRateRater::baseRate(const ApacBrokerRateInput& in) const {
    const double rate = lookup("APAC_BROKER_RATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacBrokerRateRater::validate(const ApacBrokerRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacBrokerRateRater::rateLoading(const ApacBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RATE.LOADING", 0.85);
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

double ApacBrokerRateRater::rateSurchargeByRoute(const ApacBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RATE.SURCHARGEBYROUTE", 0.85);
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

double ApacBrokerRateRater::rateLevy(const ApacBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RATE.LEVY", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerRateRater::rateCommissionByAge(const ApacBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RATE.COMMISSIONBYAGE", 0.95);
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

double ApacBrokerRateRater::rateBrokerageForPeril(const ApacBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RATE.BROKERAGEFORPERIL", 0.85);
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

double ApacBrokerRateRater::rateLevyByAge(const ApacBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RATE.LEVYBYAGE", 1.25);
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

double ApacBrokerRateRater::rateLoadingByAge(const ApacBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RATE.LOADINGBYAGE", 1.00);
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

double ApacBrokerRateRater::rateLevyForPeril(const ApacBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RATE.LEVYFORPERIL", 1.00);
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

double ApacBrokerRateRater::rateCommissionByClass(const ApacBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RATE.COMMISSIONBYCLASS", 1.10);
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

double ApacBrokerRateRater::rateSurchargeForTerm(const ApacBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RATE.SURCHARGEFORTERM", 1.25);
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

double ApacBrokerRateRater::rateExcessByRoute(const ApacBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RATE.EXCESSBYROUTE", 1.25);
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

double ApacBrokerRateRater::rateLoadingByRoute(const ApacBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RATE.LOADINGBYROUTE", 0.95);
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

double ApacBrokerRateRater::rateBrokerageByRoute(const ApacBrokerRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_RATE.BROKERAGEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
