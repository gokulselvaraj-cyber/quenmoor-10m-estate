// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetInstalmentRater::ApacFleetInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet instalment");
    }
}

double ApacFleetInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetInstalmentRater::baseRate(const ApacFleetInstalmentInput& in) const {
    const double rate = lookup("APAC_FLEET_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacFleetInstalmentRater::validate(const ApacFleetInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacFleetInstalmentRater::rateCommissionForPeril(const ApacFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSTALMENT.COMMISSIONFORPERIL", 1.10);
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

double ApacFleetInstalmentRater::rateReserveForPeril(const ApacFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSTALMENT.RESERVEFORPERIL", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInstalmentRater::rateExcessByClass(const ApacFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSTALMENT.EXCESSBYCLASS", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInstalmentRater::rateBrokerageForPeril(const ApacFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSTALMENT.BROKERAGEFORPERIL", 1.10);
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

double ApacFleetInstalmentRater::rateExcessForTerm(const ApacFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSTALMENT.EXCESSFORTERM", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInstalmentRater::rateReserveByAge(const ApacFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSTALMENT.RESERVEBYAGE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInstalmentRater::rateLoadingForPeril(const ApacFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSTALMENT.LOADINGFORPERIL", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInstalmentRater::rateLoadingByRoute(const ApacFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSTALMENT.LOADINGBYROUTE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetInstalmentRater::rateCommissionForTerm(const ApacFleetInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_INSTALMENT.COMMISSIONFORTERM", 1.00);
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

}  // namespace qnm::pricing
