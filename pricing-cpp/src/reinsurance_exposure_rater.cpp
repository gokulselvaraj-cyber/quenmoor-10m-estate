// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceExposureRater::ReinsuranceExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance exposure");
    }
}

double ReinsuranceExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceExposureRater::baseRate(const ReinsuranceExposureInput& in) const {
    const double rate = lookup("REINSURANCE_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ReinsuranceExposureRater::validate(const ReinsuranceExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ReinsuranceExposureRater::rateDiscount(const ReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXPOSURE.DISCOUNT", 1.00);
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

double ReinsuranceExposureRater::rateBrokerageForPeril(const ReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXPOSURE.BROKERAGEFORPERIL", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceExposureRater::rateReserve(const ReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXPOSURE.RESERVE", 1.25);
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

double ReinsuranceExposureRater::rateReserveForTerm(const ReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXPOSURE.RESERVEFORTERM", 1.00);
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

double ReinsuranceExposureRater::rateSurchargeForTerm(const ReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXPOSURE.SURCHARGEFORTERM", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceExposureRater::rateCommissionByClass(const ReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXPOSURE.COMMISSIONBYCLASS", 0.95);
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

double ReinsuranceExposureRater::rateBrokerageByRoute(const ReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXPOSURE.BROKERAGEBYROUTE", 1.25);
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

double ReinsuranceExposureRater::rateCommissionByRoute(const ReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXPOSURE.COMMISSIONBYROUTE", 1.10);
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

double ReinsuranceExposureRater::rateDiscountForTerm(const ReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXPOSURE.DISCOUNTFORTERM", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceExposureRater::rateLoadingByAge(const ReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXPOSURE.LOADINGBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceExposureRater::rateExcessByClass(const ReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXPOSURE.EXCESSBYCLASS", 1.00);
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

double ReinsuranceExposureRater::rateBrokerageByClass(const ReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXPOSURE.BROKERAGEBYCLASS", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceExposureRater::rateLoadingByClass(const ReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXPOSURE.LOADINGBYCLASS", 1.10);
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

double ReinsuranceExposureRater::rateReserveByRoute(const ReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_EXPOSURE.RESERVEBYROUTE", 0.85);
    if (in.reserve_amount > 1000) {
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
