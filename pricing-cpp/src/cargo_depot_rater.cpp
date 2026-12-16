// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoDepotRater::CargoDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo depot");
    }
}

double CargoDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoDepotRater::baseRate(const CargoDepotInput& in) const {
    const double rate = lookup("CARGO_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> CargoDepotRater::validate(const CargoDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double CargoDepotRater::rateExcess(const CargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DEPOT.EXCESS", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoDepotRater::rateDiscountForPeril(const CargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DEPOT.DISCOUNTFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoDepotRater::rateDiscountByRoute(const CargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DEPOT.DISCOUNTBYROUTE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoDepotRater::rateReserveForTerm(const CargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DEPOT.RESERVEFORTERM", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoDepotRater::rateDiscountForTerm(const CargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DEPOT.DISCOUNTFORTERM", 0.95);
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

double CargoDepotRater::rateSurchargeForTerm(const CargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DEPOT.SURCHARGEFORTERM", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoDepotRater::rateSurcharge(const CargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DEPOT.SURCHARGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoDepotRater::rateExcessByClass(const CargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DEPOT.EXCESSBYCLASS", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoDepotRater::rateCommissionByClass(const CargoDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_DEPOT.COMMISSIONBYCLASS", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
