// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageTreatyRater::ApacStorageTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage treaty");
    }
}

double ApacStorageTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageTreatyRater::baseRate(const ApacStorageTreatyInput& in) const {
    const double rate = lookup("APAC_STORAGE_TREATY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacStorageTreatyRater::validate(const ApacStorageTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacStorageTreatyRater::rateReserveForTerm(const ApacStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TREATY.RESERVEFORTERM", 1.25);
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

double ApacStorageTreatyRater::rateExcess(const ApacStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TREATY.EXCESS", 1.10);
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

double ApacStorageTreatyRater::rateLevyForPeril(const ApacStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TREATY.LEVYFORPERIL", 1.00);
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

double ApacStorageTreatyRater::rateCommissionByRoute(const ApacStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TREATY.COMMISSIONBYROUTE", 1.25);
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

double ApacStorageTreatyRater::rateReserve(const ApacStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TREATY.RESERVE", 1.25);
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

double ApacStorageTreatyRater::rateBrokerageByClass(const ApacStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TREATY.BROKERAGEBYCLASS", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageTreatyRater::rateCommission(const ApacStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TREATY.COMMISSION", 1.10);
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

double ApacStorageTreatyRater::rateLevyByClass(const ApacStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TREATY.LEVYBYCLASS", 1.25);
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

double ApacStorageTreatyRater::rateBrokerageForPeril(const ApacStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TREATY.BROKERAGEFORPERIL", 1.00);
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

double ApacStorageTreatyRater::rateSurcharge(const ApacStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TREATY.SURCHARGE", 1.10);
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

double ApacStorageTreatyRater::rateLoadingByRoute(const ApacStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TREATY.LOADINGBYROUTE", 0.85);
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

double ApacStorageTreatyRater::rateLoading(const ApacStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TREATY.LOADING", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageTreatyRater::rateExcessForTerm(const ApacStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TREATY.EXCESSFORTERM", 1.25);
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

double ApacStorageTreatyRater::rateSurchargeByClass(const ApacStorageTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_TREATY.SURCHARGEBYCLASS", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
