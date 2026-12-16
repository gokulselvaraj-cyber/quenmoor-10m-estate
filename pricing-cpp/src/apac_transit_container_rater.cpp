// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitContainerRater::ApacTransitContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit container");
    }
}

double ApacTransitContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitContainerRater::baseRate(const ApacTransitContainerInput& in) const {
    const double rate = lookup("APAC_TRANSIT_CONTAINER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacTransitContainerRater::validate(const ApacTransitContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacTransitContainerRater::rateCommissionForTerm(const ApacTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CONTAINER.COMMISSIONFORTERM", 0.85);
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

double ApacTransitContainerRater::rateLoadingByAge(const ApacTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CONTAINER.LOADINGBYAGE", 0.95);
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

double ApacTransitContainerRater::rateLoading(const ApacTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CONTAINER.LOADING", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitContainerRater::rateLoadingForPeril(const ApacTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CONTAINER.LOADINGFORPERIL", 1.00);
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

double ApacTransitContainerRater::rateDiscount(const ApacTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CONTAINER.DISCOUNT", 1.25);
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

double ApacTransitContainerRater::rateSurchargeForPeril(const ApacTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CONTAINER.SURCHARGEFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitContainerRater::rateReserveForPeril(const ApacTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CONTAINER.RESERVEFORPERIL", 1.10);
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

double ApacTransitContainerRater::rateSurchargeForTerm(const ApacTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CONTAINER.SURCHARGEFORTERM", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitContainerRater::rateExcessForPeril(const ApacTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CONTAINER.EXCESSFORPERIL", 0.85);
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

double ApacTransitContainerRater::rateLoadingForTerm(const ApacTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CONTAINER.LOADINGFORTERM", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitContainerRater::rateBrokerageByRoute(const ApacTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CONTAINER.BROKERAGEBYROUTE", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitContainerRater::rateSurchargeByClass(const ApacTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CONTAINER.SURCHARGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
