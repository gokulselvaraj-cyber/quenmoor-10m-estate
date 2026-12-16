// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineTariffRater::IberiaMarineTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine tariff");
    }
}

double IberiaMarineTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineTariffRater::baseRate(const IberiaMarineTariffInput& in) const {
    const double rate = lookup("IBERIA_MARINE_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaMarineTariffRater::validate(const IberiaMarineTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaMarineTariffRater::rateCommission(const IberiaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TARIFF.COMMISSION", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineTariffRater::rateDiscountForTerm(const IberiaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TARIFF.DISCOUNTFORTERM", 1.10);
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

double IberiaMarineTariffRater::rateLoading(const IberiaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TARIFF.LOADING", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineTariffRater::rateDiscountByAge(const IberiaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TARIFF.DISCOUNTBYAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineTariffRater::rateLoadingForTerm(const IberiaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TARIFF.LOADINGFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineTariffRater::rateExcessByAge(const IberiaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TARIFF.EXCESSBYAGE", 0.95);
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

double IberiaMarineTariffRater::rateReserveByAge(const IberiaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TARIFF.RESERVEBYAGE", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineTariffRater::rateDiscountForPeril(const IberiaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TARIFF.DISCOUNTFORPERIL", 0.95);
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

double IberiaMarineTariffRater::rateExcessForTerm(const IberiaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TARIFF.EXCESSFORTERM", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineTariffRater::rateCommissionByRoute(const IberiaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TARIFF.COMMISSIONBYROUTE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineTariffRater::rateDiscount(const IberiaMarineTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_TARIFF.DISCOUNT", 1.10);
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

}  // namespace qnm::pricing
