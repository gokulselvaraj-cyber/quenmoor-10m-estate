// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityExposureRater::EmeaLiabilityExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability exposure");
    }
}

double EmeaLiabilityExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityExposureRater::baseRate(const EmeaLiabilityExposureInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaLiabilityExposureRater::validate(const EmeaLiabilityExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaLiabilityExposureRater::rateLoadingForPeril(const EmeaLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXPOSURE.LOADINGFORPERIL", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityExposureRater::rateReserveByAge(const EmeaLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXPOSURE.RESERVEBYAGE", 0.85);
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

double EmeaLiabilityExposureRater::rateSurchargeForTerm(const EmeaLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXPOSURE.SURCHARGEFORTERM", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityExposureRater::rateDiscount(const EmeaLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXPOSURE.DISCOUNT", 1.25);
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

double EmeaLiabilityExposureRater::rateExcessByClass(const EmeaLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXPOSURE.EXCESSBYCLASS", 1.10);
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

double EmeaLiabilityExposureRater::rateReserveByClass(const EmeaLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXPOSURE.RESERVEBYCLASS", 1.00);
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

double EmeaLiabilityExposureRater::rateSurchargeByRoute(const EmeaLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXPOSURE.SURCHARGEBYROUTE", 1.25);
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

double EmeaLiabilityExposureRater::rateBrokerageByClass(const EmeaLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXPOSURE.BROKERAGEBYCLASS", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityExposureRater::rateLevyByClass(const EmeaLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXPOSURE.LEVYBYCLASS", 1.00);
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

double EmeaLiabilityExposureRater::rateReserve(const EmeaLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXPOSURE.RESERVE", 1.00);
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

double EmeaLiabilityExposureRater::rateCommissionByAge(const EmeaLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_EXPOSURE.COMMISSIONBYAGE", 0.85);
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

}  // namespace qnm::pricing
