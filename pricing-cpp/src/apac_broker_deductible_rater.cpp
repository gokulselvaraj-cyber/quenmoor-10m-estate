// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerDeductibleRater::ApacBrokerDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker deductible");
    }
}

double ApacBrokerDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerDeductibleRater::baseRate(const ApacBrokerDeductibleInput& in) const {
    const double rate = lookup("APAC_BROKER_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacBrokerDeductibleRater::validate(const ApacBrokerDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacBrokerDeductibleRater::rateSurchargeByClass(const ApacBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_DEDUCTIBLE.SURCHARGEBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerDeductibleRater::rateDiscountForPeril(const ApacBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_DEDUCTIBLE.DISCOUNTFORPERIL", 0.95);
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

double ApacBrokerDeductibleRater::rateLevy(const ApacBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_DEDUCTIBLE.LEVY", 1.00);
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

double ApacBrokerDeductibleRater::rateCommissionByAge(const ApacBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_DEDUCTIBLE.COMMISSIONBYAGE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerDeductibleRater::rateBrokerageForPeril(const ApacBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_DEDUCTIBLE.BROKERAGEFORPERIL", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerDeductibleRater::rateExcessForPeril(const ApacBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_DEDUCTIBLE.EXCESSFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerDeductibleRater::rateReserveByAge(const ApacBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_DEDUCTIBLE.RESERVEBYAGE", 0.85);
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

double ApacBrokerDeductibleRater::rateCommissionForPeril(const ApacBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_DEDUCTIBLE.COMMISSIONFORPERIL", 0.85);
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

double ApacBrokerDeductibleRater::rateLoading(const ApacBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_DEDUCTIBLE.LOADING", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerDeductibleRater::rateBrokerageByRoute(const ApacBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_DEDUCTIBLE.BROKERAGEBYROUTE", 0.85);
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

double ApacBrokerDeductibleRater::rateLoadingForTerm(const ApacBrokerDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_DEDUCTIBLE.LOADINGFORTERM", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
