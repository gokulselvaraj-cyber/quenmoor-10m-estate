// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitExposureRater::ApacTransitExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit exposure");
    }
}

double ApacTransitExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitExposureRater::baseRate(const ApacTransitExposureInput& in) const {
    const double rate = lookup("APAC_TRANSIT_EXPOSURE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacTransitExposureRater::validate(const ApacTransitExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacTransitExposureRater::rateSurchargeByRoute(const ApacTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXPOSURE.SURCHARGEBYROUTE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExposureRater::rateCommissionByAge(const ApacTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXPOSURE.COMMISSIONBYAGE", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExposureRater::rateReserveForPeril(const ApacTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXPOSURE.RESERVEFORPERIL", 1.10);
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

double ApacTransitExposureRater::rateReserveByClass(const ApacTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXPOSURE.RESERVEBYCLASS", 0.95);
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

double ApacTransitExposureRater::rateBrokerageByAge(const ApacTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXPOSURE.BROKERAGEBYAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExposureRater::rateDiscountByRoute(const ApacTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXPOSURE.DISCOUNTBYROUTE", 1.25);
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

double ApacTransitExposureRater::rateLoadingByRoute(const ApacTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXPOSURE.LOADINGBYROUTE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExposureRater::rateExcessByAge(const ApacTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXPOSURE.EXCESSBYAGE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitExposureRater::rateBrokerageForPeril(const ApacTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXPOSURE.BROKERAGEFORPERIL", 1.10);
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

double ApacTransitExposureRater::rateSurchargeForPeril(const ApacTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXPOSURE.SURCHARGEFORPERIL", 0.85);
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

double ApacTransitExposureRater::rateReserveByAge(const ApacTransitExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_EXPOSURE.RESERVEBYAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
