// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_offshore_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicOffshoreRateRater::NordicOffshoreRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic offshore rate");
    }
}

double NordicOffshoreRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicOffshoreRateRater::baseRate(const NordicOffshoreRateInput& in) const {
    const double rate = lookup("NORDIC_OFFSHORE_RATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicOffshoreRateRater::validate(const NordicOffshoreRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicOffshoreRateRater::rateSurchargeForTerm(const NordicOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_RATE.SURCHARGEFORTERM", 1.10);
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

double NordicOffshoreRateRater::rateReserveByClass(const NordicOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_RATE.RESERVEBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreRateRater::rateCommission(const NordicOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_RATE.COMMISSION", 1.00);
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

double NordicOffshoreRateRater::rateLevyForTerm(const NordicOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_RATE.LEVYFORTERM", 1.00);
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

double NordicOffshoreRateRater::rateCommissionByAge(const NordicOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_RATE.COMMISSIONBYAGE", 0.85);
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

double NordicOffshoreRateRater::rateExcessByRoute(const NordicOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_RATE.EXCESSBYROUTE", 0.85);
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

double NordicOffshoreRateRater::rateDiscountByClass(const NordicOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_RATE.DISCOUNTBYCLASS", 1.00);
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

double NordicOffshoreRateRater::rateDiscountByAge(const NordicOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_RATE.DISCOUNTBYAGE", 0.95);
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

double NordicOffshoreRateRater::rateLevyByAge(const NordicOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_RATE.LEVYBYAGE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreRateRater::rateLevyByClass(const NordicOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_RATE.LEVYBYCLASS", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreRateRater::rateLoadingForPeril(const NordicOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_RATE.LOADINGFORPERIL", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreRateRater::rateExcessByAge(const NordicOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_RATE.EXCESSBYAGE", 1.00);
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

double NordicOffshoreRateRater::rateCommissionByClass(const NordicOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_RATE.COMMISSIONBYCLASS", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
