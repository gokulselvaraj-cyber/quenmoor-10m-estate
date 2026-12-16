// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceSalvageRater::EmeaReinsuranceSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance salvage");
    }
}

double EmeaReinsuranceSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceSalvageRater::baseRate(const EmeaReinsuranceSalvageInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_SALVAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceSalvageRater::validate(const EmeaReinsuranceSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaReinsuranceSalvageRater::rateDiscount(const EmeaReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SALVAGE.DISCOUNT", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSalvageRater::rateDiscountByAge(const EmeaReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SALVAGE.DISCOUNTBYAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSalvageRater::rateReserve(const EmeaReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SALVAGE.RESERVE", 0.95);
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

double EmeaReinsuranceSalvageRater::rateExcessByAge(const EmeaReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SALVAGE.EXCESSBYAGE", 1.10);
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

double EmeaReinsuranceSalvageRater::rateDiscountByRoute(const EmeaReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SALVAGE.DISCOUNTBYROUTE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSalvageRater::rateCommission(const EmeaReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SALVAGE.COMMISSION", 0.95);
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

double EmeaReinsuranceSalvageRater::rateBrokerageForTerm(const EmeaReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SALVAGE.BROKERAGEFORTERM", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSalvageRater::rateCommissionForPeril(const EmeaReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SALVAGE.COMMISSIONFORPERIL", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSalvageRater::rateBrokerageForPeril(const EmeaReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SALVAGE.BROKERAGEFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSalvageRater::rateSurcharge(const EmeaReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SALVAGE.SURCHARGE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceSalvageRater::rateSurchargeByRoute(const EmeaReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_SALVAGE.SURCHARGEBYROUTE", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
