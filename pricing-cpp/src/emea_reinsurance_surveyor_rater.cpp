// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceSurveyorRater::EmeaReinsuranceSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance surveyor");
    }
}

double EmeaReinsuranceSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceSurveyorRater::baseRate(const EmeaReinsuranceSurveyorInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaReinsuranceSurveyorRater::validate(const EmeaReinsuranceSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaReinsuranceSurveyorRater::rateLoadingForPeril(const EmeaReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SURVEYOR.LOADINGFORPERIL", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSurveyorRater::rateExcess(const EmeaReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SURVEYOR.EXCESS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSurveyorRater::rateSurchargeForPeril(const EmeaReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SURVEYOR.SURCHARGEFORPERIL", 0.95);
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

double EmeaReinsuranceSurveyorRater::rateReserveByClass(const EmeaReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SURVEYOR.RESERVEBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSurveyorRater::rateLevyForPeril(const EmeaReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SURVEYOR.LEVYFORPERIL", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSurveyorRater::rateReserveForPeril(const EmeaReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SURVEYOR.RESERVEFORPERIL", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSurveyorRater::rateBrokerageByRoute(const EmeaReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SURVEYOR.BROKERAGEBYROUTE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSurveyorRater::rateLevyByAge(const EmeaReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SURVEYOR.LEVYBYAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSurveyorRater::rateSurchargeForTerm(const EmeaReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SURVEYOR.SURCHARGEFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSurveyorRater::rateExcessForTerm(const EmeaReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SURVEYOR.EXCESSFORTERM", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
