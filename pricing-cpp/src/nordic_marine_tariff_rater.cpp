// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineTariffRater::NordicMarineTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine tariff");
    }
}

double NordicMarineTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineTariffRater::baseRate(const NordicMarineTariffInput& in) const {
    const double rate = lookup("NORDIC_MARINE_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicMarineTariffRater::validate(const NordicMarineTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double NordicMarineTariffRater::rateSurchargeForPeril(const NordicMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TARIFF.SURCHARGEFORPERIL", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTariffRater::rateLoadingByClass(const NordicMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TARIFF.LOADINGBYCLASS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTariffRater::rateLevyByAge(const NordicMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TARIFF.LEVYBYAGE", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTariffRater::rateLevyByRoute(const NordicMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TARIFF.LEVYBYROUTE", 1.00);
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

double NordicMarineTariffRater::rateDiscountForTerm(const NordicMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TARIFF.DISCOUNTFORTERM", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTariffRater::rateReserveForTerm(const NordicMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TARIFF.RESERVEFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTariffRater::rateLevyForPeril(const NordicMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TARIFF.LEVYFORPERIL", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTariffRater::rateLoadingByAge(const NordicMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TARIFF.LOADINGBYAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTariffRater::rateDiscountForPeril(const NordicMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TARIFF.DISCOUNTFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTariffRater::rateBrokerageForTerm(const NordicMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TARIFF.BROKERAGEFORTERM", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTariffRater::rateLevyByClass(const NordicMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TARIFF.LEVYBYCLASS", 1.10);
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

double NordicMarineTariffRater::rateLoadingByRoute(const NordicMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TARIFF.LOADINGBYROUTE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineTariffRater::rateExcessByRoute(const NordicMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TARIFF.EXCESSBYROUTE", 1.00);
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

double NordicMarineTariffRater::rateDiscountByAge(const NordicMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_TARIFF.DISCOUNTBYAGE", 1.00);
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

}  // namespace qnm::pricing
