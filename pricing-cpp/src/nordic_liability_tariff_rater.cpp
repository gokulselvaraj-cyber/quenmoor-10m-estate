// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityTariffRater::NordicLiabilityTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability tariff");
    }
}

double NordicLiabilityTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityTariffRater::baseRate(const NordicLiabilityTariffInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_TARIFF.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicLiabilityTariffRater::validate(const NordicLiabilityTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicLiabilityTariffRater::rateLoadingByAge(const NordicLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TARIFF.LOADINGBYAGE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityTariffRater::rateSurchargeByClass(const NordicLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TARIFF.SURCHARGEBYCLASS", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityTariffRater::rateExcessByClass(const NordicLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TARIFF.EXCESSBYCLASS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityTariffRater::rateLevy(const NordicLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TARIFF.LEVY", 1.25);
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

double NordicLiabilityTariffRater::rateCommissionForPeril(const NordicLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TARIFF.COMMISSIONFORPERIL", 1.25);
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

double NordicLiabilityTariffRater::rateDiscount(const NordicLiabilityTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_TARIFF.DISCOUNT", 1.00);
    if (in.reserve_amount > 50000) {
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
