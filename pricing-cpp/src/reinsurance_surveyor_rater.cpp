// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceSurveyorRater::ReinsuranceSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance surveyor");
    }
}

double ReinsuranceSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceSurveyorRater::baseRate(const ReinsuranceSurveyorInput& in) const {
    const double rate = lookup("REINSURANCE_SURVEYOR.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ReinsuranceSurveyorRater::validate(const ReinsuranceSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ReinsuranceSurveyorRater::rateReserve(const ReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SURVEYOR.RESERVE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceSurveyorRater::rateExcessByRoute(const ReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SURVEYOR.EXCESSBYROUTE", 1.10);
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

double ReinsuranceSurveyorRater::rateDiscountByAge(const ReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SURVEYOR.DISCOUNTBYAGE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceSurveyorRater::rateReserveByAge(const ReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SURVEYOR.RESERVEBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceSurveyorRater::rateDiscount(const ReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SURVEYOR.DISCOUNT", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceSurveyorRater::rateCommissionByClass(const ReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SURVEYOR.COMMISSIONBYCLASS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceSurveyorRater::rateBrokerageByRoute(const ReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SURVEYOR.BROKERAGEBYROUTE", 1.00);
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

double ReinsuranceSurveyorRater::rateLoadingForPeril(const ReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SURVEYOR.LOADINGFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceSurveyorRater::rateLevyForTerm(const ReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SURVEYOR.LEVYFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceSurveyorRater::rateBrokerage(const ReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SURVEYOR.BROKERAGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceSurveyorRater::rateLevyByRoute(const ReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SURVEYOR.LEVYBYROUTE", 0.95);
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

double ReinsuranceSurveyorRater::rateExcessByAge(const ReinsuranceSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_SURVEYOR.EXCESSBYAGE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
