// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageSalvageRater::EmeaStorageSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage salvage");
    }
}

double EmeaStorageSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageSalvageRater::baseRate(const EmeaStorageSalvageInput& in) const {
    const double rate = lookup("EMEA_STORAGE_SALVAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaStorageSalvageRater::validate(const EmeaStorageSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double EmeaStorageSalvageRater::rateSurchargeForTerm(const EmeaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SALVAGE.SURCHARGEFORTERM", 0.95);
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

double EmeaStorageSalvageRater::rateExcess(const EmeaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SALVAGE.EXCESS", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageSalvageRater::rateBrokerageForPeril(const EmeaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SALVAGE.BROKERAGEFORPERIL", 0.95);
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

double EmeaStorageSalvageRater::rateExcessByAge(const EmeaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SALVAGE.EXCESSBYAGE", 1.25);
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

double EmeaStorageSalvageRater::rateBrokerageForTerm(const EmeaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SALVAGE.BROKERAGEFORTERM", 0.85);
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

double EmeaStorageSalvageRater::rateLoadingByClass(const EmeaStorageSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_SALVAGE.LOADINGBYCLASS", 0.85);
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

}  // namespace qnm::pricing
