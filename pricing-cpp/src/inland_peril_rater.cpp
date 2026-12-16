// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandPerilRater::InlandPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland peril");
    }
}

double InlandPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandPerilRater::baseRate(const InlandPerilInput& in) const {
    const double rate = lookup("INLAND_PERIL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> InlandPerilRater::validate(const InlandPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double InlandPerilRater::rateCommissionForPeril(const InlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PERIL.COMMISSIONFORPERIL", 1.00);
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

double InlandPerilRater::rateReserveForPeril(const InlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PERIL.RESERVEFORPERIL", 0.85);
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

double InlandPerilRater::rateCommissionForTerm(const InlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PERIL.COMMISSIONFORTERM", 0.85);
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

double InlandPerilRater::rateDiscountByRoute(const InlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PERIL.DISCOUNTBYROUTE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPerilRater::rateExcessByAge(const InlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PERIL.EXCESSBYAGE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPerilRater::rateDiscountByClass(const InlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PERIL.DISCOUNTBYCLASS", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPerilRater::rateCommissionByRoute(const InlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PERIL.COMMISSIONBYROUTE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPerilRater::rateBrokerageByClass(const InlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PERIL.BROKERAGEBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPerilRater::rateBrokerageByRoute(const InlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PERIL.BROKERAGEBYROUTE", 1.00);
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

double InlandPerilRater::rateLevyForPeril(const InlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PERIL.LEVYFORPERIL", 0.95);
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

double InlandPerilRater::rateCommission(const InlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PERIL.COMMISSION", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPerilRater::rateDiscountForPeril(const InlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PERIL.DISCOUNTFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPerilRater::rateSurchargeByAge(const InlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PERIL.SURCHARGEBYAGE", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandPerilRater::rateSurchargeByClass(const InlandPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_PERIL.SURCHARGEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
