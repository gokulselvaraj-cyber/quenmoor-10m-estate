// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoInsuredRater::IberiaCargoInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo insured");
    }
}

double IberiaCargoInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoInsuredRater::baseRate(const IberiaCargoInsuredInput& in) const {
    const double rate = lookup("IBERIA_CARGO_INSURED.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaCargoInsuredRater::validate(const IberiaCargoInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaCargoInsuredRater::rateLoadingByRoute(const IberiaCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSURED.LOADINGBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoInsuredRater::rateSurchargeByClass(const IberiaCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSURED.SURCHARGEBYCLASS", 1.25);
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

double IberiaCargoInsuredRater::rateReserve(const IberiaCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSURED.RESERVE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoInsuredRater::rateExcessForTerm(const IberiaCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSURED.EXCESSFORTERM", 0.95);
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

double IberiaCargoInsuredRater::rateLevy(const IberiaCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSURED.LEVY", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoInsuredRater::rateLevyByClass(const IberiaCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSURED.LEVYBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoInsuredRater::rateLoadingForTerm(const IberiaCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSURED.LOADINGFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoInsuredRater::rateExcessByRoute(const IberiaCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSURED.EXCESSBYROUTE", 0.85);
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

double IberiaCargoInsuredRater::rateCommissionByRoute(const IberiaCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSURED.COMMISSIONBYROUTE", 0.95);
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

double IberiaCargoInsuredRater::rateDiscountByAge(const IberiaCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSURED.DISCOUNTBYAGE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoInsuredRater::rateBrokerage(const IberiaCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSURED.BROKERAGE", 0.95);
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

double IberiaCargoInsuredRater::rateSurchargeForTerm(const IberiaCargoInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_INSURED.SURCHARGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
