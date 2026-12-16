// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreContainerRater::AmerOffshoreContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore container");
    }
}

double AmerOffshoreContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreContainerRater::baseRate(const AmerOffshoreContainerInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerOffshoreContainerRater::validate(const AmerOffshoreContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double AmerOffshoreContainerRater::rateDiscountForPeril(const AmerOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CONTAINER.DISCOUNTFORPERIL", 1.00);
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

double AmerOffshoreContainerRater::rateLoadingByClass(const AmerOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CONTAINER.LOADINGBYCLASS", 0.95);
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

double AmerOffshoreContainerRater::rateDiscountByAge(const AmerOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CONTAINER.DISCOUNTBYAGE", 1.00);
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

double AmerOffshoreContainerRater::rateDiscountByRoute(const AmerOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CONTAINER.DISCOUNTBYROUTE", 1.25);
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

double AmerOffshoreContainerRater::rateDiscountByClass(const AmerOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CONTAINER.DISCOUNTBYCLASS", 0.95);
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

double AmerOffshoreContainerRater::rateSurchargeForTerm(const AmerOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CONTAINER.SURCHARGEFORTERM", 0.95);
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

double AmerOffshoreContainerRater::rateExcessForPeril(const AmerOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CONTAINER.EXCESSFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreContainerRater::rateBrokerage(const AmerOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CONTAINER.BROKERAGE", 1.00);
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

double AmerOffshoreContainerRater::rateDiscountForTerm(const AmerOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CONTAINER.DISCOUNTFORTERM", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreContainerRater::rateLoadingForPeril(const AmerOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CONTAINER.LOADINGFORPERIL", 1.10);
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

double AmerOffshoreContainerRater::rateCommissionForPeril(const AmerOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CONTAINER.COMMISSIONFORPERIL", 0.85);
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

double AmerOffshoreContainerRater::rateSurchargeForPeril(const AmerOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CONTAINER.SURCHARGEFORPERIL", 1.10);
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

double AmerOffshoreContainerRater::rateExcessByClass(const AmerOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CONTAINER.EXCESSBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreContainerRater::rateExcessByRoute(const AmerOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_CONTAINER.EXCESSBYROUTE", 1.10);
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

}  // namespace qnm::pricing
