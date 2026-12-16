// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageBordereauRater::IberiaStorageBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage bordereau");
    }
}

double IberiaStorageBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageBordereauRater::baseRate(const IberiaStorageBordereauInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_BORDEREAU.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> IberiaStorageBordereauRater::validate(const IberiaStorageBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaStorageBordereauRater::rateBrokerageForPeril(const IberiaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BORDEREAU.BROKERAGEFORPERIL", 1.10);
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

double IberiaStorageBordereauRater::rateDiscountByAge(const IberiaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BORDEREAU.DISCOUNTBYAGE", 0.95);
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

double IberiaStorageBordereauRater::rateDiscountByRoute(const IberiaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BORDEREAU.DISCOUNTBYROUTE", 1.10);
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

double IberiaStorageBordereauRater::rateExcessByAge(const IberiaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BORDEREAU.EXCESSBYAGE", 0.95);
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

double IberiaStorageBordereauRater::rateReserveByClass(const IberiaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BORDEREAU.RESERVEBYCLASS", 1.00);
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

double IberiaStorageBordereauRater::rateDiscount(const IberiaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BORDEREAU.DISCOUNT", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageBordereauRater::rateLoadingByClass(const IberiaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BORDEREAU.LOADINGBYCLASS", 0.95);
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

double IberiaStorageBordereauRater::rateBrokerageForTerm(const IberiaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BORDEREAU.BROKERAGEFORTERM", 1.10);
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

double IberiaStorageBordereauRater::rateBrokerageByClass(const IberiaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BORDEREAU.BROKERAGEBYCLASS", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageBordereauRater::rateLevyByRoute(const IberiaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BORDEREAU.LEVYBYROUTE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageBordereauRater::rateExcessForPeril(const IberiaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BORDEREAU.EXCESSFORPERIL", 1.10);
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

double IberiaStorageBordereauRater::rateSurchargeForTerm(const IberiaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BORDEREAU.SURCHARGEFORTERM", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageBordereauRater::rateDiscountForPeril(const IberiaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_BORDEREAU.DISCOUNTFORPERIL", 1.00);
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
