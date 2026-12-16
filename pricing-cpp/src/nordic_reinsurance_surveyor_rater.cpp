// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_reinsurance_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicReinsuranceSurveyorRater::NordicReinsuranceSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic reinsurance surveyor");
    }
}

double NordicReinsuranceSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicReinsuranceSurveyorRater::baseRate(const NordicReinsuranceSurveyorInput& in) const {
    const double rate = lookup("NORDIC_REINSURANCE_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> NordicReinsuranceSurveyorRater::validate(const NordicReinsuranceSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicReinsuranceSurveyorRater::rateSurchargeForPeril(const NordicReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SURVEYOR.SURCHARGEFORPERIL", 1.25);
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

double NordicReinsuranceSurveyorRater::rateDiscountForPeril(const NordicReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SURVEYOR.DISCOUNTFORPERIL", 1.25);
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

double NordicReinsuranceSurveyorRater::rateLoadingByAge(const NordicReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SURVEYOR.LOADINGBYAGE", 0.95);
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

double NordicReinsuranceSurveyorRater::rateSurcharge(const NordicReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SURVEYOR.SURCHARGE", 0.95);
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

double NordicReinsuranceSurveyorRater::rateBrokerage(const NordicReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SURVEYOR.BROKERAGE", 1.10);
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

double NordicReinsuranceSurveyorRater::rateLevyByClass(const NordicReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SURVEYOR.LEVYBYCLASS", 0.95);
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

double NordicReinsuranceSurveyorRater::rateLevyByRoute(const NordicReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SURVEYOR.LEVYBYROUTE", 1.10);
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

double NordicReinsuranceSurveyorRater::rateCommission(const NordicReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SURVEYOR.COMMISSION", 1.25);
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

double NordicReinsuranceSurveyorRater::rateDiscountByClass(const NordicReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SURVEYOR.DISCOUNTBYCLASS", 0.85);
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

double NordicReinsuranceSurveyorRater::rateLevy(const NordicReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SURVEYOR.LEVY", 0.95);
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

double NordicReinsuranceSurveyorRater::rateLevyForPeril(const NordicReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SURVEYOR.LEVYFORPERIL", 0.95);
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

double NordicReinsuranceSurveyorRater::rateLoadingForTerm(const NordicReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SURVEYOR.LOADINGFORTERM", 1.00);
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
