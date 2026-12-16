// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandSalvageRater::EmeaInlandSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland salvage");
    }
}

double EmeaInlandSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandSalvageRater::baseRate(const EmeaInlandSalvageInput& in) const {
    const double rate = lookup("EMEA_INLAND_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaInlandSalvageRater::validate(const EmeaInlandSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double EmeaInlandSalvageRater::rateExcessByRoute(const EmeaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SALVAGE.EXCESSBYROUTE", 0.85);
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

double EmeaInlandSalvageRater::rateLoadingByClass(const EmeaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SALVAGE.LOADINGBYCLASS", 0.85);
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

double EmeaInlandSalvageRater::rateSurcharge(const EmeaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SALVAGE.SURCHARGE", 0.85);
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

double EmeaInlandSalvageRater::rateDiscount(const EmeaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SALVAGE.DISCOUNT", 0.95);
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

double EmeaInlandSalvageRater::rateCommissionForPeril(const EmeaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SALVAGE.COMMISSIONFORPERIL", 0.95);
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

double EmeaInlandSalvageRater::rateReserveByAge(const EmeaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SALVAGE.RESERVEBYAGE", 1.00);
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

double EmeaInlandSalvageRater::rateReserveForPeril(const EmeaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SALVAGE.RESERVEFORPERIL", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSalvageRater::rateReserve(const EmeaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SALVAGE.RESERVE", 1.10);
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

double EmeaInlandSalvageRater::rateDiscountByAge(const EmeaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SALVAGE.DISCOUNTBYAGE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSalvageRater::rateCommission(const EmeaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SALVAGE.COMMISSION", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSalvageRater::rateLevyByClass(const EmeaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SALVAGE.LEVYBYCLASS", 0.85);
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

double EmeaInlandSalvageRater::rateSurchargeForTerm(const EmeaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SALVAGE.SURCHARGEFORTERM", 0.85);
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

double EmeaInlandSalvageRater::rateExcessByClass(const EmeaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SALVAGE.EXCESSBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandSalvageRater::rateBrokerageForTerm(const EmeaInlandSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_SALVAGE.BROKERAGEFORTERM", 1.00);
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

}  // namespace qnm::pricing
