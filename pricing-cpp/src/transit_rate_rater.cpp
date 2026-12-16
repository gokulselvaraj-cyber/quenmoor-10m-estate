// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitRateRater::TransitRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit rate");
    }
}

double TransitRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitRateRater::baseRate(const TransitRateInput& in) const {
    const double rate = lookup("TRANSIT_RATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> TransitRateRater::validate(const TransitRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double TransitRateRater::rateExcessByRoute(const TransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RATE.EXCESSBYROUTE", 0.95);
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

double TransitRateRater::rateExcessByAge(const TransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RATE.EXCESSBYAGE", 1.25);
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

double TransitRateRater::rateLoadingForPeril(const TransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RATE.LOADINGFORPERIL", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRateRater::rateReserveByAge(const TransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RATE.RESERVEBYAGE", 0.95);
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

double TransitRateRater::rateSurchargeForPeril(const TransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RATE.SURCHARGEFORPERIL", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRateRater::rateBrokerageForTerm(const TransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RATE.BROKERAGEFORTERM", 1.00);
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

double TransitRateRater::rateCommissionByRoute(const TransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RATE.COMMISSIONBYROUTE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitRateRater::rateLoading(const TransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RATE.LOADING", 1.25);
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

double TransitRateRater::rateExcess(const TransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RATE.EXCESS", 0.85);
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

double TransitRateRater::rateSurchargeByClass(const TransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_RATE.SURCHARGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
