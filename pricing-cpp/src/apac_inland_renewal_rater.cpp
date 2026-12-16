// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandRenewalRater::ApacInlandRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland renewal");
    }
}

double ApacInlandRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandRenewalRater::baseRate(const ApacInlandRenewalInput& in) const {
    const double rate = lookup("APAC_INLAND_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacInlandRenewalRater::validate(const ApacInlandRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacInlandRenewalRater::rateExcessForPeril(const ApacInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RENEWAL.EXCESSFORPERIL", 1.10);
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

double ApacInlandRenewalRater::rateBrokerageForPeril(const ApacInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RENEWAL.BROKERAGEFORPERIL", 0.85);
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

double ApacInlandRenewalRater::rateBrokerageByAge(const ApacInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RENEWAL.BROKERAGEBYAGE", 0.85);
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

double ApacInlandRenewalRater::rateSurchargeForPeril(const ApacInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RENEWAL.SURCHARGEFORPERIL", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandRenewalRater::rateSurchargeByRoute(const ApacInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RENEWAL.SURCHARGEBYROUTE", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandRenewalRater::rateDiscountByRoute(const ApacInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RENEWAL.DISCOUNTBYROUTE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandRenewalRater::rateCommissionForTerm(const ApacInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RENEWAL.COMMISSIONFORTERM", 1.00);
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

double ApacInlandRenewalRater::rateLoadingForPeril(const ApacInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RENEWAL.LOADINGFORPERIL", 1.25);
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

double ApacInlandRenewalRater::rateDiscountForPeril(const ApacInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RENEWAL.DISCOUNTFORPERIL", 1.00);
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

double ApacInlandRenewalRater::rateReserveByAge(const ApacInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RENEWAL.RESERVEBYAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandRenewalRater::rateDiscount(const ApacInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RENEWAL.DISCOUNT", 1.00);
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

double ApacInlandRenewalRater::rateLevyForPeril(const ApacInlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_RENEWAL.LEVYFORPERIL", 0.95);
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

}  // namespace qnm::pricing
