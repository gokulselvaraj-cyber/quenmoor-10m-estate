// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceWarrantyRater::ApacReinsuranceWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance warranty");
    }
}

double ApacReinsuranceWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceWarrantyRater::baseRate(const ApacReinsuranceWarrantyInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_WARRANTY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceWarrantyRater::validate(const ApacReinsuranceWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ApacReinsuranceWarrantyRater::rateBrokerageByAge(const ApacReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_WARRANTY.BROKERAGEBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceWarrantyRater::rateDiscountForPeril(const ApacReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_WARRANTY.DISCOUNTFORPERIL", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceWarrantyRater::rateSurcharge(const ApacReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_WARRANTY.SURCHARGE", 1.10);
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

double ApacReinsuranceWarrantyRater::rateExcessByRoute(const ApacReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_WARRANTY.EXCESSBYROUTE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceWarrantyRater::rateDiscountForTerm(const ApacReinsuranceWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_WARRANTY.DISCOUNTFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
