// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoContainerRater::ApacCargoContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo container");
    }
}

double ApacCargoContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoContainerRater::baseRate(const ApacCargoContainerInput& in) const {
    const double rate = lookup("APAC_CARGO_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacCargoContainerRater::validate(const ApacCargoContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacCargoContainerRater::rateDiscountByClass(const ApacCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONTAINER.DISCOUNTBYCLASS", 1.25);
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

double ApacCargoContainerRater::rateDiscount(const ApacCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONTAINER.DISCOUNT", 1.10);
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

double ApacCargoContainerRater::rateLevy(const ApacCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONTAINER.LEVY", 1.00);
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

double ApacCargoContainerRater::rateLevyByRoute(const ApacCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONTAINER.LEVYBYROUTE", 0.95);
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

double ApacCargoContainerRater::rateSurchargeByClass(const ApacCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONTAINER.SURCHARGEBYCLASS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoContainerRater::rateLevyForPeril(const ApacCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONTAINER.LEVYFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoContainerRater::rateBrokerageByAge(const ApacCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONTAINER.BROKERAGEBYAGE", 1.25);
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

double ApacCargoContainerRater::rateBrokerageForPeril(const ApacCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONTAINER.BROKERAGEFORPERIL", 1.25);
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

double ApacCargoContainerRater::rateReserveForPeril(const ApacCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CONTAINER.RESERVEFORPERIL", 1.25);
    if (in.gross_amount > 50000) {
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
