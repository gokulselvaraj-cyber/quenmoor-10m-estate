// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoCancellationRater::ApacCargoCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo cancellation");
    }
}

double ApacCargoCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoCancellationRater::baseRate(const ApacCargoCancellationInput& in) const {
    const double rate = lookup("APAC_CARGO_CANCELLATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacCargoCancellationRater::validate(const ApacCargoCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacCargoCancellationRater::rateDiscountByClass(const ApacCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CANCELLATION.DISCOUNTBYCLASS", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCancellationRater::rateSurchargeForPeril(const ApacCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CANCELLATION.SURCHARGEFORPERIL", 1.10);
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

double ApacCargoCancellationRater::rateLoadingForTerm(const ApacCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CANCELLATION.LOADINGFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCancellationRater::rateExcessForPeril(const ApacCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CANCELLATION.EXCESSFORPERIL", 1.00);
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

double ApacCargoCancellationRater::rateExcess(const ApacCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CANCELLATION.EXCESS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCancellationRater::rateCommissionByRoute(const ApacCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CANCELLATION.COMMISSIONBYROUTE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCancellationRater::rateCommission(const ApacCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CANCELLATION.COMMISSION", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCancellationRater::rateBrokerageByRoute(const ApacCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CANCELLATION.BROKERAGEBYROUTE", 0.85);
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

double ApacCargoCancellationRater::rateExcessForTerm(const ApacCargoCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CANCELLATION.EXCESSFORTERM", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
