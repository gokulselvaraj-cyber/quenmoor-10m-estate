// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityInsuredRater::ApacLiabilityInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability insured");
    }
}

double ApacLiabilityInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityInsuredRater::baseRate(const ApacLiabilityInsuredInput& in) const {
    const double rate = lookup("APAC_LIABILITY_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacLiabilityInsuredRater::validate(const ApacLiabilityInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacLiabilityInsuredRater::rateReserveForTerm(const ApacLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSURED.RESERVEFORTERM", 0.85);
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

double ApacLiabilityInsuredRater::rateLevyForTerm(const ApacLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSURED.LEVYFORTERM", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInsuredRater::rateDiscountByAge(const ApacLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSURED.DISCOUNTBYAGE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInsuredRater::rateCommission(const ApacLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSURED.COMMISSION", 0.85);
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

double ApacLiabilityInsuredRater::rateLevyByAge(const ApacLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSURED.LEVYBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInsuredRater::rateSurcharge(const ApacLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSURED.SURCHARGE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInsuredRater::rateSurchargeByAge(const ApacLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSURED.SURCHARGEBYAGE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInsuredRater::rateSurchargeForTerm(const ApacLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSURED.SURCHARGEFORTERM", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityInsuredRater::rateSurchargeByRoute(const ApacLiabilityInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_INSURED.SURCHARGEBYROUTE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
