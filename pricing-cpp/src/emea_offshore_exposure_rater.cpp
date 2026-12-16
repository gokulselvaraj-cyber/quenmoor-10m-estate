// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreExposureRater::EmeaOffshoreExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore exposure");
    }
}

double EmeaOffshoreExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreExposureRater::baseRate(const EmeaOffshoreExposureInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_EXPOSURE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreExposureRater::validate(const EmeaOffshoreExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaOffshoreExposureRater::rateBrokerageByAge(const EmeaOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_EXPOSURE.BROKERAGEBYAGE", 1.25);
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

double EmeaOffshoreExposureRater::rateCommissionByRoute(const EmeaOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_EXPOSURE.COMMISSIONBYROUTE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreExposureRater::rateReserveForPeril(const EmeaOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_EXPOSURE.RESERVEFORPERIL", 1.10);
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

double EmeaOffshoreExposureRater::rateLoadingByAge(const EmeaOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_EXPOSURE.LOADINGBYAGE", 0.95);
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

double EmeaOffshoreExposureRater::rateSurchargeByRoute(const EmeaOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_EXPOSURE.SURCHARGEBYROUTE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
