// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/cargo_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

CargoCommissionRater::CargoCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for cargo commission");
    }
}

double CargoCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double CargoCommissionRater::baseRate(const CargoCommissionInput& in) const {
    const double rate = lookup("CARGO_COMMISSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> CargoCommissionRater::validate(const CargoCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double CargoCommissionRater::rateSurchargeForPeril(const CargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COMMISSION.SURCHARGEFORPERIL", 1.00);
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

double CargoCommissionRater::rateCommissionByAge(const CargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COMMISSION.COMMISSIONBYAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCommissionRater::rateLevyForPeril(const CargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COMMISSION.LEVYFORPERIL", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCommissionRater::rateLevyByAge(const CargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COMMISSION.LEVYBYAGE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCommissionRater::rateBrokerageForPeril(const CargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COMMISSION.BROKERAGEFORPERIL", 0.95);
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

double CargoCommissionRater::rateExcessForPeril(const CargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COMMISSION.EXCESSFORPERIL", 1.10);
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

double CargoCommissionRater::rateExcessByRoute(const CargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COMMISSION.EXCESSBYROUTE", 1.00);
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

double CargoCommissionRater::rateDiscountByAge(const CargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COMMISSION.DISCOUNTBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double CargoCommissionRater::rateSurchargeByClass(const CargoCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("CARGO_COMMISSION.SURCHARGEBYCLASS", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
