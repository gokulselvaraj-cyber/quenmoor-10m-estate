// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreVoyageRater::EmeaOffshoreVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore voyage");
    }
}

double EmeaOffshoreVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreVoyageRater::baseRate(const EmeaOffshoreVoyageInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaOffshoreVoyageRater::validate(const EmeaOffshoreVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaOffshoreVoyageRater::rateBrokerageByRoute(const EmeaOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VOYAGE.BROKERAGEBYROUTE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreVoyageRater::rateLevyForPeril(const EmeaOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VOYAGE.LEVYFORPERIL", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreVoyageRater::rateCommissionByAge(const EmeaOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VOYAGE.COMMISSIONBYAGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreVoyageRater::rateReserveByClass(const EmeaOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VOYAGE.RESERVEBYCLASS", 0.85);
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

double EmeaOffshoreVoyageRater::rateExcessForTerm(const EmeaOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_VOYAGE.EXCESSFORTERM", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
