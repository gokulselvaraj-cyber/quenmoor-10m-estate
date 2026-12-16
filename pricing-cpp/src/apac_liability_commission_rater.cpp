// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityCommissionRater::ApacLiabilityCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability commission");
    }
}

double ApacLiabilityCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityCommissionRater::baseRate(const ApacLiabilityCommissionInput& in) const {
    const double rate = lookup("APAC_LIABILITY_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacLiabilityCommissionRater::validate(const ApacLiabilityCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacLiabilityCommissionRater::rateCommission(const ApacLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COMMISSION.COMMISSION", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCommissionRater::rateSurchargeByClass(const ApacLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COMMISSION.SURCHARGEBYCLASS", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCommissionRater::rateSurchargeForTerm(const ApacLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COMMISSION.SURCHARGEFORTERM", 1.00);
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

double ApacLiabilityCommissionRater::rateReserveByClass(const ApacLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COMMISSION.RESERVEBYCLASS", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCommissionRater::rateBrokerageByAge(const ApacLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COMMISSION.BROKERAGEBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCommissionRater::rateLevyByClass(const ApacLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COMMISSION.LEVYBYCLASS", 1.10);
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

double ApacLiabilityCommissionRater::rateLevyForTerm(const ApacLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COMMISSION.LEVYFORTERM", 1.10);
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

double ApacLiabilityCommissionRater::rateLoadingByAge(const ApacLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COMMISSION.LOADINGBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityCommissionRater::rateExcess(const ApacLiabilityCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_COMMISSION.EXCESS", 1.00);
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
