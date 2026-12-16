// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceInsuredRater::ApacReinsuranceInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance insured");
    }
}

double ApacReinsuranceInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceInsuredRater::baseRate(const ApacReinsuranceInsuredInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceInsuredRater::validate(const ApacReinsuranceInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double ApacReinsuranceInsuredRater::rateReserveForPeril(const ApacReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSURED.RESERVEFORPERIL", 1.25);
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

double ApacReinsuranceInsuredRater::rateSurchargeForTerm(const ApacReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSURED.SURCHARGEFORTERM", 1.00);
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

double ApacReinsuranceInsuredRater::rateBrokerage(const ApacReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSURED.BROKERAGE", 0.95);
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

double ApacReinsuranceInsuredRater::rateExcessByAge(const ApacReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSURED.EXCESSBYAGE", 1.25);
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

double ApacReinsuranceInsuredRater::rateDiscount(const ApacReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSURED.DISCOUNT", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceInsuredRater::rateCommissionByClass(const ApacReinsuranceInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_INSURED.COMMISSIONBYCLASS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
