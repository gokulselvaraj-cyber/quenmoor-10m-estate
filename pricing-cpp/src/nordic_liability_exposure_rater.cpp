// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityExposureRater::NordicLiabilityExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability exposure");
    }
}

double NordicLiabilityExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityExposureRater::baseRate(const NordicLiabilityExposureInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_EXPOSURE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicLiabilityExposureRater::validate(const NordicLiabilityExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double NordicLiabilityExposureRater::rateCommissionByRoute(const NordicLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXPOSURE.COMMISSIONBYROUTE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityExposureRater::rateLoadingByRoute(const NordicLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXPOSURE.LOADINGBYROUTE", 1.10);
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

double NordicLiabilityExposureRater::rateDiscount(const NordicLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXPOSURE.DISCOUNT", 1.10);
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

double NordicLiabilityExposureRater::rateSurchargeForPeril(const NordicLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXPOSURE.SURCHARGEFORPERIL", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityExposureRater::rateSurcharge(const NordicLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXPOSURE.SURCHARGE", 0.95);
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

double NordicLiabilityExposureRater::rateReserveByClass(const NordicLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXPOSURE.RESERVEBYCLASS", 0.85);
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

double NordicLiabilityExposureRater::rateSurchargeByRoute(const NordicLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXPOSURE.SURCHARGEBYROUTE", 1.00);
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

double NordicLiabilityExposureRater::rateBrokerageForPeril(const NordicLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXPOSURE.BROKERAGEFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityExposureRater::rateLevyByRoute(const NordicLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_EXPOSURE.LEVYBYROUTE", 1.00);
    if (in.quantity > 50000) {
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
