// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_inland_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicInlandTreatyRater::NordicInlandTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic inland treaty");
    }
}

double NordicInlandTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicInlandTreatyRater::baseRate(const NordicInlandTreatyInput& in) const {
    const double rate = lookup("NORDIC_INLAND_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicInlandTreatyRater::validate(const NordicInlandTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double NordicInlandTreatyRater::rateReserveByClass(const NordicInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TREATY.RESERVEBYCLASS", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandTreatyRater::rateDiscountByAge(const NordicInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TREATY.DISCOUNTBYAGE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandTreatyRater::rateCommissionForTerm(const NordicInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TREATY.COMMISSIONFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandTreatyRater::rateLevy(const NordicInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TREATY.LEVY", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandTreatyRater::rateReserveByAge(const NordicInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TREATY.RESERVEBYAGE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandTreatyRater::rateLevyForTerm(const NordicInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TREATY.LEVYFORTERM", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandTreatyRater::rateSurchargeByRoute(const NordicInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TREATY.SURCHARGEBYROUTE", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandTreatyRater::rateSurchargeForPeril(const NordicInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TREATY.SURCHARGEFORPERIL", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandTreatyRater::rateReserveForTerm(const NordicInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TREATY.RESERVEFORTERM", 0.95);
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

double NordicInlandTreatyRater::rateSurchargeByClass(const NordicInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TREATY.SURCHARGEBYCLASS", 1.00);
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

double NordicInlandTreatyRater::rateBrokerageByClass(const NordicInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TREATY.BROKERAGEBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicInlandTreatyRater::rateReserveForPeril(const NordicInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_INLAND_TREATY.RESERVEFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
