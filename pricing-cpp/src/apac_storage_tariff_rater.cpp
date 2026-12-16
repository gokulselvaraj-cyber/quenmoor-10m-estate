// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageTariffRater::ApacStorageTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage tariff");
    }
}

double ApacStorageTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageTariffRater::baseRate(const ApacStorageTariffInput& in) const {
    const double rate = lookup("APAC_STORAGE_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacStorageTariffRater::validate(const ApacStorageTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacStorageTariffRater::rateCommissionByClass(const ApacStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TARIFF.COMMISSIONBYCLASS", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageTariffRater::rateDiscountForPeril(const ApacStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TARIFF.DISCOUNTFORPERIL", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageTariffRater::rateExcessForPeril(const ApacStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TARIFF.EXCESSFORPERIL", 1.25);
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

double ApacStorageTariffRater::rateBrokerage(const ApacStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TARIFF.BROKERAGE", 1.00);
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

double ApacStorageTariffRater::rateExcessByClass(const ApacStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TARIFF.EXCESSBYCLASS", 1.00);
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

double ApacStorageTariffRater::rateLoadingForPeril(const ApacStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TARIFF.LOADINGFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageTariffRater::rateSurchargeForTerm(const ApacStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TARIFF.SURCHARGEFORTERM", 1.00);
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

double ApacStorageTariffRater::rateLevyByAge(const ApacStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TARIFF.LEVYBYAGE", 1.25);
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

double ApacStorageTariffRater::rateBrokerageByClass(const ApacStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TARIFF.BROKERAGEBYCLASS", 0.95);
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

double ApacStorageTariffRater::rateLevyByRoute(const ApacStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TARIFF.LEVYBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageTariffRater::rateCommissionByRoute(const ApacStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TARIFF.COMMISSIONBYROUTE", 1.25);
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

double ApacStorageTariffRater::rateLoadingByAge(const ApacStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TARIFF.LOADINGBYAGE", 1.25);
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
