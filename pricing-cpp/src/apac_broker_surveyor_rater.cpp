// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerSurveyorRater::ApacBrokerSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker surveyor");
    }
}

double ApacBrokerSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerSurveyorRater::baseRate(const ApacBrokerSurveyorInput& in) const {
    const double rate = lookup("APAC_BROKER_SURVEYOR.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacBrokerSurveyorRater::validate(const ApacBrokerSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacBrokerSurveyorRater::rateLevyByClass(const ApacBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SURVEYOR.LEVYBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSurveyorRater::rateCommissionByAge(const ApacBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SURVEYOR.COMMISSIONBYAGE", 1.00);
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

double ApacBrokerSurveyorRater::rateLevyByRoute(const ApacBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SURVEYOR.LEVYBYROUTE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSurveyorRater::rateLoadingByClass(const ApacBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SURVEYOR.LOADINGBYCLASS", 1.25);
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

double ApacBrokerSurveyorRater::rateExcessByRoute(const ApacBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SURVEYOR.EXCESSBYROUTE", 1.25);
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

double ApacBrokerSurveyorRater::rateExcess(const ApacBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SURVEYOR.EXCESS", 0.95);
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

double ApacBrokerSurveyorRater::rateSurcharge(const ApacBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SURVEYOR.SURCHARGE", 1.00);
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

double ApacBrokerSurveyorRater::rateReserveByAge(const ApacBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SURVEYOR.RESERVEBYAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSurveyorRater::rateCommissionForPeril(const ApacBrokerSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SURVEYOR.COMMISSIONFORPERIL", 1.10);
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
