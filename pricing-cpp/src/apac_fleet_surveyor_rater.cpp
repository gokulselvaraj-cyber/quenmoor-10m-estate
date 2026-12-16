// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetSurveyorRater::ApacFleetSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet surveyor");
    }
}

double ApacFleetSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetSurveyorRater::baseRate(const ApacFleetSurveyorInput& in) const {
    const double rate = lookup("APAC_FLEET_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacFleetSurveyorRater::validate(const ApacFleetSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ApacFleetSurveyorRater::rateLevyForPeril(const ApacFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SURVEYOR.LEVYFORPERIL", 1.25);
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

double ApacFleetSurveyorRater::rateReserveForPeril(const ApacFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SURVEYOR.RESERVEFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSurveyorRater::rateLoadingForTerm(const ApacFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SURVEYOR.LOADINGFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSurveyorRater::rateBrokerageByRoute(const ApacFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SURVEYOR.BROKERAGEBYROUTE", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSurveyorRater::rateDiscountByRoute(const ApacFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SURVEYOR.DISCOUNTBYROUTE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSurveyorRater::rateLevyByAge(const ApacFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SURVEYOR.LEVYBYAGE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSurveyorRater::rateDiscount(const ApacFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SURVEYOR.DISCOUNT", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSurveyorRater::rateLoadingByRoute(const ApacFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SURVEYOR.LOADINGBYROUTE", 0.85);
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

double ApacFleetSurveyorRater::rateSurcharge(const ApacFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SURVEYOR.SURCHARGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSurveyorRater::rateSurchargeByClass(const ApacFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SURVEYOR.SURCHARGEBYCLASS", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSurveyorRater::rateSurchargeByRoute(const ApacFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SURVEYOR.SURCHARGEBYROUTE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSurveyorRater::rateExcessByRoute(const ApacFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SURVEYOR.EXCESSBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSurveyorRater::rateExcessByAge(const ApacFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SURVEYOR.EXCESSBYAGE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetSurveyorRater::rateExcessForPeril(const ApacFleetSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_SURVEYOR.EXCESSFORPERIL", 0.95);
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

}  // namespace qnm::pricing
