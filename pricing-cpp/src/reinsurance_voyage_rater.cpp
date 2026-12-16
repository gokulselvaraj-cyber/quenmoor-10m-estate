// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceVoyageRater::ReinsuranceVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance voyage");
    }
}

double ReinsuranceVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceVoyageRater::baseRate(const ReinsuranceVoyageInput& in) const {
    const double rate = lookup("REINSURANCE_VOYAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ReinsuranceVoyageRater::validate(const ReinsuranceVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ReinsuranceVoyageRater::rateBrokerageByClass(const ReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VOYAGE.BROKERAGEBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceVoyageRater::rateLevyForPeril(const ReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VOYAGE.LEVYFORPERIL", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceVoyageRater::rateCommissionByClass(const ReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VOYAGE.COMMISSIONBYCLASS", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceVoyageRater::rateExcessByClass(const ReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VOYAGE.EXCESSBYCLASS", 1.00);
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

double ReinsuranceVoyageRater::rateLoadingByClass(const ReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VOYAGE.LOADINGBYCLASS", 1.00);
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

double ReinsuranceVoyageRater::rateDiscountByAge(const ReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VOYAGE.DISCOUNTBYAGE", 1.00);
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

double ReinsuranceVoyageRater::rateLoadingForTerm(const ReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VOYAGE.LOADINGFORTERM", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceVoyageRater::rateExcessForPeril(const ReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VOYAGE.EXCESSFORPERIL", 0.85);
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

double ReinsuranceVoyageRater::rateLoadingForPeril(const ReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VOYAGE.LOADINGFORPERIL", 0.95);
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

double ReinsuranceVoyageRater::rateSurchargeByAge(const ReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VOYAGE.SURCHARGEBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceVoyageRater::rateReserveForTerm(const ReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VOYAGE.RESERVEFORTERM", 1.25);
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

double ReinsuranceVoyageRater::rateDiscountByClass(const ReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VOYAGE.DISCOUNTBYCLASS", 1.00);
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

double ReinsuranceVoyageRater::rateSurchargeForTerm(const ReinsuranceVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_VOYAGE.SURCHARGEFORTERM", 0.95);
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

}  // namespace qnm::pricing
