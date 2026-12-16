// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandRenewalRater::InlandRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland renewal");
    }
}

double InlandRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandRenewalRater::baseRate(const InlandRenewalInput& in) const {
    const double rate = lookup("INLAND_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> InlandRenewalRater::validate(const InlandRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double InlandRenewalRater::rateSurchargeByRoute(const InlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RENEWAL.SURCHARGEBYROUTE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandRenewalRater::rateSurchargeByAge(const InlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RENEWAL.SURCHARGEBYAGE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandRenewalRater::rateLoadingByAge(const InlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RENEWAL.LOADINGBYAGE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandRenewalRater::rateExcessByClass(const InlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RENEWAL.EXCESSBYCLASS", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandRenewalRater::rateLevyByAge(const InlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RENEWAL.LEVYBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandRenewalRater::rateLevyForPeril(const InlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RENEWAL.LEVYFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandRenewalRater::rateReserveByAge(const InlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RENEWAL.RESERVEBYAGE", 0.95);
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

double InlandRenewalRater::rateCommissionByClass(const InlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RENEWAL.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandRenewalRater::rateReserveByRoute(const InlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RENEWAL.RESERVEBYROUTE", 1.10);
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

double InlandRenewalRater::rateLevyByRoute(const InlandRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RENEWAL.LEVYBYROUTE", 1.00);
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

}  // namespace qnm::pricing
