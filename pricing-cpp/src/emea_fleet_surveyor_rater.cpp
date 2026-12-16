// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetSurveyorRater::EmeaFleetSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet surveyor");
    }
}

double EmeaFleetSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetSurveyorRater::baseRate(const EmeaFleetSurveyorInput& in) const {
    const double rate = lookup("EMEA_FLEET_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaFleetSurveyorRater::validate(const EmeaFleetSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double EmeaFleetSurveyorRater::rateLoading(const EmeaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SURVEYOR.LOADING", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetSurveyorRater::rateExcessByRoute(const EmeaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SURVEYOR.EXCESSBYROUTE", 0.95);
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

double EmeaFleetSurveyorRater::rateLevyByClass(const EmeaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SURVEYOR.LEVYBYCLASS", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetSurveyorRater::rateCommission(const EmeaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SURVEYOR.COMMISSION", 1.00);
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

double EmeaFleetSurveyorRater::rateLoadingForPeril(const EmeaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SURVEYOR.LOADINGFORPERIL", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetSurveyorRater::rateCommissionForPeril(const EmeaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SURVEYOR.COMMISSIONFORPERIL", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetSurveyorRater::rateLevy(const EmeaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SURVEYOR.LEVY", 1.25);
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

double EmeaFleetSurveyorRater::rateSurcharge(const EmeaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SURVEYOR.SURCHARGE", 1.00);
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

double EmeaFleetSurveyorRater::rateReserveForTerm(const EmeaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SURVEYOR.RESERVEFORTERM", 1.25);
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

double EmeaFleetSurveyorRater::rateCommissionByAge(const EmeaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SURVEYOR.COMMISSIONBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetSurveyorRater::rateDiscount(const EmeaFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_SURVEYOR.DISCOUNT", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
