// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerPerilRater::ApacBrokerPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker peril");
    }
}

double ApacBrokerPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerPerilRater::baseRate(const ApacBrokerPerilInput& in) const {
    const double rate = lookup("APAC_BROKER_PERIL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacBrokerPerilRater::validate(const ApacBrokerPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacBrokerPerilRater::rateBrokerageForPeril(const ApacBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PERIL.BROKERAGEFORPERIL", 0.85);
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

double ApacBrokerPerilRater::rateExcess(const ApacBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PERIL.EXCESS", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerPerilRater::rateBrokerage(const ApacBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PERIL.BROKERAGE", 1.10);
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

double ApacBrokerPerilRater::rateLevyForPeril(const ApacBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PERIL.LEVYFORPERIL", 1.00);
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

double ApacBrokerPerilRater::rateExcessForTerm(const ApacBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PERIL.EXCESSFORTERM", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerPerilRater::rateCommissionForPeril(const ApacBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PERIL.COMMISSIONFORPERIL", 0.85);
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

double ApacBrokerPerilRater::rateCommissionForTerm(const ApacBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PERIL.COMMISSIONFORTERM", 1.00);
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

double ApacBrokerPerilRater::rateLevyByRoute(const ApacBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PERIL.LEVYBYROUTE", 0.95);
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

double ApacBrokerPerilRater::rateLoadingForTerm(const ApacBrokerPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_PERIL.LOADINGFORTERM", 1.00);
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
