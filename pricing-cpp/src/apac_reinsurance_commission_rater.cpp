// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceCommissionRater::ApacReinsuranceCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance commission");
    }
}

double ApacReinsuranceCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceCommissionRater::baseRate(const ApacReinsuranceCommissionInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceCommissionRater::validate(const ApacReinsuranceCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacReinsuranceCommissionRater::rateBrokerageForTerm(const ApacReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COMMISSION.BROKERAGEFORTERM", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCommissionRater::rateReserveByRoute(const ApacReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COMMISSION.RESERVEBYROUTE", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCommissionRater::rateDiscountByClass(const ApacReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COMMISSION.DISCOUNTBYCLASS", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCommissionRater::rateSurchargeByClass(const ApacReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COMMISSION.SURCHARGEBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCommissionRater::rateSurchargeForPeril(const ApacReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COMMISSION.SURCHARGEFORPERIL", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCommissionRater::rateLevy(const ApacReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COMMISSION.LEVY", 0.95);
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

double ApacReinsuranceCommissionRater::rateCommissionForTerm(const ApacReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COMMISSION.COMMISSIONFORTERM", 1.10);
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

double ApacReinsuranceCommissionRater::rateDiscount(const ApacReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COMMISSION.DISCOUNT", 0.95);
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

double ApacReinsuranceCommissionRater::rateCommissionByRoute(const ApacReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COMMISSION.COMMISSIONBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCommissionRater::rateSurcharge(const ApacReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COMMISSION.SURCHARGE", 0.85);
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

double ApacReinsuranceCommissionRater::rateDiscountForPeril(const ApacReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COMMISSION.DISCOUNTFORPERIL", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceCommissionRater::rateReserveForPeril(const ApacReinsuranceCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_COMMISSION.RESERVEFORPERIL", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
