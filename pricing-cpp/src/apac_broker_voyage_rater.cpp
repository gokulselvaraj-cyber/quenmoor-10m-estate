// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerVoyageRater::ApacBrokerVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker voyage");
    }
}

double ApacBrokerVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerVoyageRater::baseRate(const ApacBrokerVoyageInput& in) const {
    const double rate = lookup("APAC_BROKER_VOYAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacBrokerVoyageRater::validate(const ApacBrokerVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacBrokerVoyageRater::rateLoading(const ApacBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_VOYAGE.LOADING", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerVoyageRater::rateSurchargeByRoute(const ApacBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_VOYAGE.SURCHARGEBYROUTE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerVoyageRater::rateLoadingForPeril(const ApacBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_VOYAGE.LOADINGFORPERIL", 0.85);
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

double ApacBrokerVoyageRater::rateSurchargeForPeril(const ApacBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_VOYAGE.SURCHARGEFORPERIL", 1.10);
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

double ApacBrokerVoyageRater::rateLevyForPeril(const ApacBrokerVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_VOYAGE.LEVYFORPERIL", 0.85);
    if (in.gross_weight_kg > 25000000) {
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
