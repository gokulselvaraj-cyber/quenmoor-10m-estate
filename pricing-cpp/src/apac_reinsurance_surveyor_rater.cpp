// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceSurveyorRater::ApacReinsuranceSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance surveyor");
    }
}

double ApacReinsuranceSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceSurveyorRater::baseRate(const ApacReinsuranceSurveyorInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacReinsuranceSurveyorRater::validate(const ApacReinsuranceSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacReinsuranceSurveyorRater::rateExcessForTerm(const ApacReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SURVEYOR.EXCESSFORTERM", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSurveyorRater::rateLoadingByAge(const ApacReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SURVEYOR.LOADINGBYAGE", 0.85);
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

double ApacReinsuranceSurveyorRater::rateBrokerage(const ApacReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SURVEYOR.BROKERAGE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSurveyorRater::rateSurchargeByAge(const ApacReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SURVEYOR.SURCHARGEBYAGE", 1.00);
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

double ApacReinsuranceSurveyorRater::rateReserveByClass(const ApacReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SURVEYOR.RESERVEBYCLASS", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSurveyorRater::rateReserveByRoute(const ApacReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SURVEYOR.RESERVEBYROUTE", 0.95);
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

double ApacReinsuranceSurveyorRater::rateDiscountByRoute(const ApacReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SURVEYOR.DISCOUNTBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSurveyorRater::rateExcess(const ApacReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SURVEYOR.EXCESS", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSurveyorRater::rateLevy(const ApacReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SURVEYOR.LEVY", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSurveyorRater::rateLoading(const ApacReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SURVEYOR.LOADING", 1.00);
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

double ApacReinsuranceSurveyorRater::rateLoadingByClass(const ApacReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SURVEYOR.LOADINGBYCLASS", 0.95);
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

double ApacReinsuranceSurveyorRater::rateLevyByClass(const ApacReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SURVEYOR.LEVYBYCLASS", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSurveyorRater::rateSurchargeForPeril(const ApacReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SURVEYOR.SURCHARGEFORPERIL", 0.95);
    if (in.sum_insured > 1000000) {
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
