// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceReserveRater::ApacReinsuranceReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance reserve");
    }
}

double ApacReinsuranceReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceReserveRater::baseRate(const ApacReinsuranceReserveInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_RESERVE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacReinsuranceReserveRater::validate(const ApacReinsuranceReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacReinsuranceReserveRater::rateCommissionByClass(const ApacReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RESERVE.COMMISSIONBYCLASS", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceReserveRater::rateSurchargeByClass(const ApacReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RESERVE.SURCHARGEBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceReserveRater::rateExcessForTerm(const ApacReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RESERVE.EXCESSFORTERM", 0.85);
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

double ApacReinsuranceReserveRater::rateReserveByClass(const ApacReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RESERVE.RESERVEBYCLASS", 1.25);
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

double ApacReinsuranceReserveRater::rateLoadingByClass(const ApacReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RESERVE.LOADINGBYCLASS", 0.85);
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

double ApacReinsuranceReserveRater::rateCommissionForTerm(const ApacReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RESERVE.COMMISSIONFORTERM", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceReserveRater::rateDiscountByAge(const ApacReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RESERVE.DISCOUNTBYAGE", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceReserveRater::rateBrokerageByClass(const ApacReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RESERVE.BROKERAGEBYCLASS", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceReserveRater::rateReserveForPeril(const ApacReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RESERVE.RESERVEFORPERIL", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceReserveRater::rateBrokerageByAge(const ApacReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RESERVE.BROKERAGEBYAGE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceReserveRater::rateBrokerage(const ApacReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RESERVE.BROKERAGE", 1.00);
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

double ApacReinsuranceReserveRater::rateLoadingForPeril(const ApacReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RESERVE.LOADINGFORPERIL", 1.00);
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

double ApacReinsuranceReserveRater::rateReserveByAge(const ApacReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RESERVE.RESERVEBYAGE", 1.25);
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

}  // namespace qnm::pricing
