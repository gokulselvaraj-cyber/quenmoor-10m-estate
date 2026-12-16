// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_reinsurance_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaReinsuranceWarrantyRater::IberiaReinsuranceWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia reinsurance warranty");
    }
}

double IberiaReinsuranceWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaReinsuranceWarrantyRater::baseRate(const IberiaReinsuranceWarrantyInput& in) const {
    const double rate = lookup("IBERIA_REINSURANCE_WARRANTY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaReinsuranceWarrantyRater::validate(const IberiaReinsuranceWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaReinsuranceWarrantyRater::rateDiscountByAge(const IberiaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_WARRANTY.DISCOUNTBYAGE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceWarrantyRater::rateExcessForTerm(const IberiaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_WARRANTY.EXCESSFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceWarrantyRater::rateCommissionByRoute(const IberiaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_WARRANTY.COMMISSIONBYROUTE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceWarrantyRater::rateBrokerageForPeril(const IberiaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_WARRANTY.BROKERAGEFORPERIL", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceWarrantyRater::rateLoading(const IberiaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_WARRANTY.LOADING", 1.10);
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

double IberiaReinsuranceWarrantyRater::rateExcessByClass(const IberiaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_WARRANTY.EXCESSBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceWarrantyRater::rateReserveForPeril(const IberiaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_WARRANTY.RESERVEFORPERIL", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceWarrantyRater::rateSurchargeByAge(const IberiaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_WARRANTY.SURCHARGEBYAGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceWarrantyRater::rateBrokerage(const IberiaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_WARRANTY.BROKERAGE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaReinsuranceWarrantyRater::rateSurchargeByRoute(const IberiaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_WARRANTY.SURCHARGEBYROUTE", 1.10);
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

double IberiaReinsuranceWarrantyRater::rateLevyByAge(const IberiaReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_REINSURANCE_WARRANTY.LEVYBYAGE", 0.85);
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

}  // namespace qnm::pricing
