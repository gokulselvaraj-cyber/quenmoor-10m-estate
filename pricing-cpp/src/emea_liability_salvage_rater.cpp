// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilitySalvageRater::EmeaLiabilitySalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability salvage");
    }
}

double EmeaLiabilitySalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilitySalvageRater::baseRate(const EmeaLiabilitySalvageInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaLiabilitySalvageRater::validate(const EmeaLiabilitySalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaLiabilitySalvageRater::rateDiscountByClass(const EmeaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SALVAGE.DISCOUNTBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySalvageRater::rateDiscountByAge(const EmeaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SALVAGE.DISCOUNTBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySalvageRater::rateExcessByAge(const EmeaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SALVAGE.EXCESSBYAGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySalvageRater::rateCommission(const EmeaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SALVAGE.COMMISSION", 0.95);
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

double EmeaLiabilitySalvageRater::rateReserveForPeril(const EmeaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SALVAGE.RESERVEFORPERIL", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySalvageRater::rateLevy(const EmeaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SALVAGE.LEVY", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySalvageRater::rateLoadingByRoute(const EmeaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SALVAGE.LOADINGBYROUTE", 0.95);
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

double EmeaLiabilitySalvageRater::rateBrokerageByClass(const EmeaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SALVAGE.BROKERAGEBYCLASS", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySalvageRater::rateReserveByClass(const EmeaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SALVAGE.RESERVEBYCLASS", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySalvageRater::rateExcessForPeril(const EmeaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SALVAGE.EXCESSFORPERIL", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySalvageRater::rateDiscountForPeril(const EmeaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SALVAGE.DISCOUNTFORPERIL", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySalvageRater::rateLevyByRoute(const EmeaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SALVAGE.LEVYBYROUTE", 0.95);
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

double EmeaLiabilitySalvageRater::rateDiscountForTerm(const EmeaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SALVAGE.DISCOUNTFORTERM", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilitySalvageRater::rateReserveForTerm(const EmeaLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_SALVAGE.RESERVEFORTERM", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
