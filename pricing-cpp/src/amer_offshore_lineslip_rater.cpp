// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_lineslip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreLineslipRater::AmerOffshoreLineslipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore lineslip");
    }
}

double AmerOffshoreLineslipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreLineslipRater::baseRate(const AmerOffshoreLineslipInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_LINESLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerOffshoreLineslipRater::validate(const AmerOffshoreLineslipInput& in) const {
    std::vector<std::string> problems;
    if (in.lineslip_no.empty()) problems.emplace_back("lineslip no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double AmerOffshoreLineslipRater::rateLoadingForPeril(const AmerOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LINESLIP.LOADINGFORPERIL", 1.10);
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

double AmerOffshoreLineslipRater::rateCommissionByRoute(const AmerOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LINESLIP.COMMISSIONBYROUTE", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreLineslipRater::rateReserveForTerm(const AmerOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LINESLIP.RESERVEFORTERM", 0.85);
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

double AmerOffshoreLineslipRater::rateCommission(const AmerOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LINESLIP.COMMISSION", 1.10);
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

double AmerOffshoreLineslipRater::rateReserveForPeril(const AmerOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LINESLIP.RESERVEFORPERIL", 0.85);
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

double AmerOffshoreLineslipRater::rateExcessForPeril(const AmerOffshoreLineslipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_LINESLIP.EXCESSFORPERIL", 0.85);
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

}  // namespace qnm::pricing
