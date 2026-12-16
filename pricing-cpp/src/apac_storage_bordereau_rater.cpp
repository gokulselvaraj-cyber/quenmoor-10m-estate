// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageBordereauRater::ApacStorageBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage bordereau");
    }
}

double ApacStorageBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageBordereauRater::baseRate(const ApacStorageBordereauInput& in) const {
    const double rate = lookup("APAC_STORAGE_BORDEREAU.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacStorageBordereauRater::validate(const ApacStorageBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacStorageBordereauRater::rateReserveForPeril(const ApacStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BORDEREAU.RESERVEFORPERIL", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBordereauRater::rateSurchargeByRoute(const ApacStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BORDEREAU.SURCHARGEBYROUTE", 1.25);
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

double ApacStorageBordereauRater::rateLevyByAge(const ApacStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BORDEREAU.LEVYBYAGE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBordereauRater::rateExcessByRoute(const ApacStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BORDEREAU.EXCESSBYROUTE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBordereauRater::rateReserveForTerm(const ApacStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BORDEREAU.RESERVEFORTERM", 1.00);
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

double ApacStorageBordereauRater::rateExcessForPeril(const ApacStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BORDEREAU.EXCESSFORPERIL", 1.25);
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

double ApacStorageBordereauRater::rateReserveByAge(const ApacStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BORDEREAU.RESERVEBYAGE", 1.25);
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

double ApacStorageBordereauRater::rateReserve(const ApacStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BORDEREAU.RESERVE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBordereauRater::rateExcess(const ApacStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BORDEREAU.EXCESS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBordereauRater::rateSurchargeForTerm(const ApacStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BORDEREAU.SURCHARGEFORTERM", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBordereauRater::rateSurchargeForPeril(const ApacStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BORDEREAU.SURCHARGEFORPERIL", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBordereauRater::rateLoadingForTerm(const ApacStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BORDEREAU.LOADINGFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageBordereauRater::rateDiscountForPeril(const ApacStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_BORDEREAU.DISCOUNTFORPERIL", 0.95);
    if (in.tax_amount > 50000) {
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
