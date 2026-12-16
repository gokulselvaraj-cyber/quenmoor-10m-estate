// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetSurveyorRater::NordicFleetSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet surveyor");
    }
}

double NordicFleetSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetSurveyorRater::baseRate(const NordicFleetSurveyorInput& in) const {
    const double rate = lookup("NORDIC_FLEET_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicFleetSurveyorRater::validate(const NordicFleetSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double NordicFleetSurveyorRater::rateExcessForTerm(const NordicFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SURVEYOR.EXCESSFORTERM", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetSurveyorRater::rateLevyByClass(const NordicFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SURVEYOR.LEVYBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetSurveyorRater::rateLevy(const NordicFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SURVEYOR.LEVY", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetSurveyorRater::rateBrokerageForTerm(const NordicFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SURVEYOR.BROKERAGEFORTERM", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetSurveyorRater::rateReserveForTerm(const NordicFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SURVEYOR.RESERVEFORTERM", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetSurveyorRater::rateSurchargeForPeril(const NordicFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SURVEYOR.SURCHARGEFORPERIL", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetSurveyorRater::rateExcessByRoute(const NordicFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SURVEYOR.EXCESSBYROUTE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetSurveyorRater::rateLoadingByClass(const NordicFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SURVEYOR.LOADINGBYCLASS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetSurveyorRater::rateSurcharge(const NordicFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SURVEYOR.SURCHARGE", 0.95);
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

double NordicFleetSurveyorRater::rateCommissionByAge(const NordicFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SURVEYOR.COMMISSIONBYAGE", 0.85);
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

double NordicFleetSurveyorRater::rateCommissionForPeril(const NordicFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_SURVEYOR.COMMISSIONFORPERIL", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
