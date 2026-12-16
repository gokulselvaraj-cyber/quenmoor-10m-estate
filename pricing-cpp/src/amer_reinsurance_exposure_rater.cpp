// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceExposureRater::AmerReinsuranceExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance exposure");
    }
}

double AmerReinsuranceExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceExposureRater::baseRate(const AmerReinsuranceExposureInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_EXPOSURE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerReinsuranceExposureRater::validate(const AmerReinsuranceExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerReinsuranceExposureRater::rateSurchargeByClass(const AmerReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXPOSURE.SURCHARGEBYCLASS", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExposureRater::rateExcessForPeril(const AmerReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXPOSURE.EXCESSFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExposureRater::rateSurchargeForPeril(const AmerReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXPOSURE.SURCHARGEFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExposureRater::rateCommissionForPeril(const AmerReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXPOSURE.COMMISSIONFORPERIL", 1.25);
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

double AmerReinsuranceExposureRater::rateLevyForPeril(const AmerReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXPOSURE.LEVYFORPERIL", 1.10);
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

double AmerReinsuranceExposureRater::rateBrokerageForTerm(const AmerReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXPOSURE.BROKERAGEFORTERM", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExposureRater::rateReserveByAge(const AmerReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXPOSURE.RESERVEBYAGE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExposureRater::rateBrokerage(const AmerReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXPOSURE.BROKERAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExposureRater::rateSurchargeForTerm(const AmerReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXPOSURE.SURCHARGEFORTERM", 1.25);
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

double AmerReinsuranceExposureRater::rateReserveByClass(const AmerReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXPOSURE.RESERVEBYCLASS", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExposureRater::rateExcessForTerm(const AmerReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXPOSURE.EXCESSFORTERM", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExposureRater::rateLoadingForPeril(const AmerReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXPOSURE.LOADINGFORPERIL", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExposureRater::rateBrokerageByClass(const AmerReinsuranceExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXPOSURE.BROKERAGEBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
