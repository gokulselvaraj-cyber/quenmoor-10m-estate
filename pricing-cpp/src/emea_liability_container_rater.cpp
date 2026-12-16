// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityContainerRater::EmeaLiabilityContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability container");
    }
}

double EmeaLiabilityContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityContainerRater::baseRate(const EmeaLiabilityContainerInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaLiabilityContainerRater::validate(const EmeaLiabilityContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaLiabilityContainerRater::rateLoadingForPeril(const EmeaLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONTAINER.LOADINGFORPERIL", 1.10);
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

double EmeaLiabilityContainerRater::rateLevyByRoute(const EmeaLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONTAINER.LEVYBYROUTE", 0.85);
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

double EmeaLiabilityContainerRater::rateReserveByRoute(const EmeaLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONTAINER.RESERVEBYROUTE", 0.95);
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

double EmeaLiabilityContainerRater::rateSurchargeByClass(const EmeaLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONTAINER.SURCHARGEBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityContainerRater::rateDiscountByRoute(const EmeaLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONTAINER.DISCOUNTBYROUTE", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityContainerRater::rateExcessByAge(const EmeaLiabilityContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_CONTAINER.EXCESSBYAGE", 0.95);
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

}  // namespace qnm::pricing
