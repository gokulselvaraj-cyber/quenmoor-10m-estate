// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreExposureRater::AmerOffshoreExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore exposure");
    }
}

double AmerOffshoreExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreExposureRater::baseRate(const AmerOffshoreExposureInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_EXPOSURE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerOffshoreExposureRater::validate(const AmerOffshoreExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerOffshoreExposureRater::rateDiscountForPeril(const AmerOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXPOSURE.DISCOUNTFORPERIL", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExposureRater::rateExcessByAge(const AmerOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXPOSURE.EXCESSBYAGE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExposureRater::rateLoading(const AmerOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXPOSURE.LOADING", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExposureRater::rateReserveForPeril(const AmerOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXPOSURE.RESERVEFORPERIL", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExposureRater::rateLoadingByRoute(const AmerOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXPOSURE.LOADINGBYROUTE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExposureRater::rateDiscount(const AmerOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXPOSURE.DISCOUNT", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExposureRater::rateLevy(const AmerOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXPOSURE.LEVY", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExposureRater::rateCommission(const AmerOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXPOSURE.COMMISSION", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExposureRater::rateCommissionForTerm(const AmerOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXPOSURE.COMMISSIONFORTERM", 0.85);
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

double AmerOffshoreExposureRater::rateSurchargeForTerm(const AmerOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXPOSURE.SURCHARGEFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreExposureRater::rateLevyForPeril(const AmerOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_EXPOSURE.LEVYFORPERIL", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
