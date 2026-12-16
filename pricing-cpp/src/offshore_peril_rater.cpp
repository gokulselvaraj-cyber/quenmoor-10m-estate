// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshorePerilRater::OffshorePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore peril");
    }
}

double OffshorePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshorePerilRater::baseRate(const OffshorePerilInput& in) const {
    const double rate = lookup("OFFSHORE_PERIL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> OffshorePerilRater::validate(const OffshorePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double OffshorePerilRater::rateCommissionByAge(const OffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PERIL.COMMISSIONBYAGE", 1.10);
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

double OffshorePerilRater::rateReserveByRoute(const OffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PERIL.RESERVEBYROUTE", 0.85);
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

double OffshorePerilRater::rateExcess(const OffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PERIL.EXCESS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePerilRater::rateLevy(const OffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PERIL.LEVY", 0.85);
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

double OffshorePerilRater::rateExcessForTerm(const OffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PERIL.EXCESSFORTERM", 1.25);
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

double OffshorePerilRater::rateCommissionForTerm(const OffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PERIL.COMMISSIONFORTERM", 1.00);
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

double OffshorePerilRater::rateLevyByClass(const OffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PERIL.LEVYBYCLASS", 1.00);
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

double OffshorePerilRater::rateLoading(const OffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PERIL.LOADING", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshorePerilRater::rateDiscountForTerm(const OffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PERIL.DISCOUNTFORTERM", 0.85);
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

double OffshorePerilRater::rateSurchargeByRoute(const OffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PERIL.SURCHARGEBYROUTE", 0.85);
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

double OffshorePerilRater::rateReserve(const OffshorePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_PERIL.RESERVE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
