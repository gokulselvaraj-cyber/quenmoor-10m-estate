// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandInsuredRater::ApacInlandInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland insured");
    }
}

double ApacInlandInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandInsuredRater::baseRate(const ApacInlandInsuredInput& in) const {
    const double rate = lookup("APAC_INLAND_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacInlandInsuredRater::validate(const ApacInlandInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacInlandInsuredRater::rateExcessByAge(const ApacInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSURED.EXCESSBYAGE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInsuredRater::rateReserve(const ApacInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSURED.RESERVE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInsuredRater::rateLevyForTerm(const ApacInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSURED.LEVYFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInsuredRater::rateBrokerageByClass(const ApacInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSURED.BROKERAGEBYCLASS", 0.95);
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

double ApacInlandInsuredRater::rateLoadingByRoute(const ApacInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSURED.LOADINGBYROUTE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInsuredRater::rateSurcharge(const ApacInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSURED.SURCHARGE", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInsuredRater::rateCommissionByAge(const ApacInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSURED.COMMISSIONBYAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInsuredRater::rateCommissionForTerm(const ApacInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSURED.COMMISSIONFORTERM", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInsuredRater::rateExcess(const ApacInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSURED.EXCESS", 0.85);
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

double ApacInlandInsuredRater::rateBrokerageByAge(const ApacInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSURED.BROKERAGEBYAGE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInsuredRater::rateCommissionForPeril(const ApacInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSURED.COMMISSIONFORPERIL", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInsuredRater::rateLoadingForTerm(const ApacInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSURED.LOADINGFORTERM", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandInsuredRater::rateSurchargeForTerm(const ApacInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSURED.SURCHARGEFORTERM", 1.10);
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

double ApacInlandInsuredRater::rateReserveForPeril(const ApacInlandInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_INSURED.RESERVEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
