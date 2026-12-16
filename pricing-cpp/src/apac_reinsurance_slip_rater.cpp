// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceSlipRater::ApacReinsuranceSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance slip");
    }
}

double ApacReinsuranceSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceSlipRater::baseRate(const ApacReinsuranceSlipInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceSlipRater::validate(const ApacReinsuranceSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacReinsuranceSlipRater::rateDiscountByClass(const ApacReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SLIP.DISCOUNTBYCLASS", 0.95);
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

double ApacReinsuranceSlipRater::rateSurchargeByRoute(const ApacReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SLIP.SURCHARGEBYROUTE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSlipRater::rateCommissionByClass(const ApacReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SLIP.COMMISSIONBYCLASS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSlipRater::rateLevyForPeril(const ApacReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SLIP.LEVYFORPERIL", 1.00);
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

double ApacReinsuranceSlipRater::rateSurchargeByAge(const ApacReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SLIP.SURCHARGEBYAGE", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSlipRater::rateExcessByRoute(const ApacReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SLIP.EXCESSBYROUTE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSlipRater::rateLoadingForPeril(const ApacReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SLIP.LOADINGFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSlipRater::rateBrokerage(const ApacReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SLIP.BROKERAGE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
