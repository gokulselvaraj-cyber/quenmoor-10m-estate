// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageSalvageRater::StorageSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage salvage");
    }
}

double StorageSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageSalvageRater::baseRate(const StorageSalvageInput& in) const {
    const double rate = lookup("STORAGE_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> StorageSalvageRater::validate(const StorageSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double StorageSalvageRater::rateExcessForPeril(const StorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SALVAGE.EXCESSFORPERIL", 0.95);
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

double StorageSalvageRater::rateLevyByClass(const StorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SALVAGE.LEVYBYCLASS", 1.00);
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

double StorageSalvageRater::rateLevyByRoute(const StorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SALVAGE.LEVYBYROUTE", 1.25);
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

double StorageSalvageRater::rateExcessByAge(const StorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SALVAGE.EXCESSBYAGE", 0.95);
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

double StorageSalvageRater::rateSurchargeByAge(const StorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SALVAGE.SURCHARGEBYAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageSalvageRater::rateCommission(const StorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SALVAGE.COMMISSION", 0.95);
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

double StorageSalvageRater::rateSurcharge(const StorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SALVAGE.SURCHARGE", 0.95);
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

double StorageSalvageRater::rateDiscountForPeril(const StorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SALVAGE.DISCOUNTFORPERIL", 1.00);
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

double StorageSalvageRater::rateReserve(const StorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SALVAGE.RESERVE", 0.95);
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

double StorageSalvageRater::rateReserveForPeril(const StorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SALVAGE.RESERVEFORPERIL", 1.00);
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

double StorageSalvageRater::rateSurchargeByClass(const StorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SALVAGE.SURCHARGEBYCLASS", 1.25);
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

double StorageSalvageRater::rateLoadingByAge(const StorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SALVAGE.LOADINGBYAGE", 1.00);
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

double StorageSalvageRater::rateLevy(const StorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SALVAGE.LEVY", 1.10);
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

double StorageSalvageRater::rateReserveForTerm(const StorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_SALVAGE.RESERVEFORTERM", 0.85);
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
