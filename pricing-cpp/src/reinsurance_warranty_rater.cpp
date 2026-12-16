// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceWarrantyRater::ReinsuranceWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance warranty");
    }
}

double ReinsuranceWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceWarrantyRater::baseRate(const ReinsuranceWarrantyInput& in) const {
    const double rate = lookup("REINSURANCE_WARRANTY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ReinsuranceWarrantyRater::validate(const ReinsuranceWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ReinsuranceWarrantyRater::rateReserveByClass(const ReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_WARRANTY.RESERVEBYCLASS", 0.95);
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

double ReinsuranceWarrantyRater::rateBrokerageByRoute(const ReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_WARRANTY.BROKERAGEBYROUTE", 1.25);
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

double ReinsuranceWarrantyRater::rateLevyForPeril(const ReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_WARRANTY.LEVYFORPERIL", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceWarrantyRater::rateReserve(const ReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_WARRANTY.RESERVE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceWarrantyRater::rateLoadingByAge(const ReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_WARRANTY.LOADINGBYAGE", 0.95);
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

double ReinsuranceWarrantyRater::rateSurchargeByRoute(const ReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_WARRANTY.SURCHARGEBYROUTE", 0.85);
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

double ReinsuranceWarrantyRater::rateBrokerageByClass(const ReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_WARRANTY.BROKERAGEBYCLASS", 0.85);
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

double ReinsuranceWarrantyRater::rateCommissionByRoute(const ReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_WARRANTY.COMMISSIONBYROUTE", 0.95);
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

double ReinsuranceWarrantyRater::rateReserveForTerm(const ReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_WARRANTY.RESERVEFORTERM", 0.95);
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

}  // namespace qnm::pricing
