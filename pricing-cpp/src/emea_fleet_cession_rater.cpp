// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_fleet_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaFleetCessionRater::EmeaFleetCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea fleet cession");
    }
}

double EmeaFleetCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaFleetCessionRater::baseRate(const EmeaFleetCessionInput& in) const {
    const double rate = lookup("EMEA_FLEET_CESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaFleetCessionRater::validate(const EmeaFleetCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaFleetCessionRater::rateBrokerageForPeril(const EmeaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CESSION.BROKERAGEFORPERIL", 1.00);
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

double EmeaFleetCessionRater::rateLevyByAge(const EmeaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CESSION.LEVYBYAGE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCessionRater::rateSurchargeForPeril(const EmeaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CESSION.SURCHARGEFORPERIL", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCessionRater::rateExcessForPeril(const EmeaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CESSION.EXCESSFORPERIL", 0.85);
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

double EmeaFleetCessionRater::rateReserveByRoute(const EmeaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CESSION.RESERVEBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCessionRater::rateLoadingByRoute(const EmeaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CESSION.LOADINGBYROUTE", 1.25);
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

double EmeaFleetCessionRater::rateLoading(const EmeaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CESSION.LOADING", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCessionRater::rateBrokerageByAge(const EmeaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CESSION.BROKERAGEBYAGE", 0.95);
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

double EmeaFleetCessionRater::rateLoadingForTerm(const EmeaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CESSION.LOADINGFORTERM", 1.00);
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

double EmeaFleetCessionRater::rateBrokerage(const EmeaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CESSION.BROKERAGE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaFleetCessionRater::rateExcess(const EmeaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CESSION.EXCESS", 1.00);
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

double EmeaFleetCessionRater::rateLoadingForPeril(const EmeaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CESSION.LOADINGFORPERIL", 0.95);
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

double EmeaFleetCessionRater::rateCommissionForTerm(const EmeaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CESSION.COMMISSIONFORTERM", 1.25);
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

double EmeaFleetCessionRater::rateReserveByAge(const EmeaFleetCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_FLEET_CESSION.RESERVEBYAGE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
