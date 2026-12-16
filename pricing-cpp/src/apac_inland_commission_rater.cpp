// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandCommissionRater::ApacInlandCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland commission");
    }
}

double ApacInlandCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandCommissionRater::baseRate(const ApacInlandCommissionInput& in) const {
    const double rate = lookup("APAC_INLAND_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacInlandCommissionRater::validate(const ApacInlandCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacInlandCommissionRater::rateCommissionByAge(const ApacInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COMMISSION.COMMISSIONBYAGE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCommissionRater::rateReserveForTerm(const ApacInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COMMISSION.RESERVEFORTERM", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCommissionRater::rateExcess(const ApacInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COMMISSION.EXCESS", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCommissionRater::rateDiscountForPeril(const ApacInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COMMISSION.DISCOUNTFORPERIL", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCommissionRater::rateCommissionByClass(const ApacInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COMMISSION.COMMISSIONBYCLASS", 1.10);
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

double ApacInlandCommissionRater::rateLevyByAge(const ApacInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COMMISSION.LEVYBYAGE", 1.10);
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

double ApacInlandCommissionRater::rateSurchargeByAge(const ApacInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COMMISSION.SURCHARGEBYAGE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCommissionRater::rateCommissionForTerm(const ApacInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COMMISSION.COMMISSIONFORTERM", 0.85);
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

double ApacInlandCommissionRater::rateBrokerageByAge(const ApacInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COMMISSION.BROKERAGEBYAGE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCommissionRater::rateReserveByClass(const ApacInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COMMISSION.RESERVEBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCommissionRater::rateBrokerageByRoute(const ApacInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COMMISSION.BROKERAGEBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCommissionRater::rateLoadingByClass(const ApacInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COMMISSION.LOADINGBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCommissionRater::rateDiscountByClass(const ApacInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COMMISSION.DISCOUNTBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandCommissionRater::rateLoading(const ApacInlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_COMMISSION.LOADING", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
