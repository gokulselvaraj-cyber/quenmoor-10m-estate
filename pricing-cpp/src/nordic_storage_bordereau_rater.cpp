// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_storage_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicStorageBordereauRater::NordicStorageBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic storage bordereau");
    }
}

double NordicStorageBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicStorageBordereauRater::baseRate(const NordicStorageBordereauInput& in) const {
    const double rate = lookup("NORDIC_STORAGE_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> NordicStorageBordereauRater::validate(const NordicStorageBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double NordicStorageBordereauRater::rateReserveForPeril(const NordicStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BORDEREAU.RESERVEFORPERIL", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageBordereauRater::rateLevy(const NordicStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BORDEREAU.LEVY", 0.95);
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

double NordicStorageBordereauRater::rateLevyForTerm(const NordicStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BORDEREAU.LEVYFORTERM", 0.85);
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

double NordicStorageBordereauRater::rateDiscountForTerm(const NordicStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BORDEREAU.DISCOUNTFORTERM", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageBordereauRater::rateSurchargeForTerm(const NordicStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BORDEREAU.SURCHARGEFORTERM", 0.95);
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

double NordicStorageBordereauRater::rateLevyByRoute(const NordicStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BORDEREAU.LEVYBYROUTE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageBordereauRater::rateExcessByClass(const NordicStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BORDEREAU.EXCESSBYCLASS", 0.95);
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

double NordicStorageBordereauRater::rateCommissionByRoute(const NordicStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BORDEREAU.COMMISSIONBYROUTE", 0.95);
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

double NordicStorageBordereauRater::rateLevyForPeril(const NordicStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BORDEREAU.LEVYFORPERIL", 0.85);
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

double NordicStorageBordereauRater::rateExcessByRoute(const NordicStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BORDEREAU.EXCESSBYROUTE", 1.00);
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

double NordicStorageBordereauRater::rateSurchargeByRoute(const NordicStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BORDEREAU.SURCHARGEBYROUTE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageBordereauRater::rateBrokerage(const NordicStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BORDEREAU.BROKERAGE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicStorageBordereauRater::rateSurchargeByAge(const NordicStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BORDEREAU.SURCHARGEBYAGE", 1.25);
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

double NordicStorageBordereauRater::rateCommissionByAge(const NordicStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_STORAGE_BORDEREAU.COMMISSIONBYAGE", 1.00);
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

}  // namespace qnm::pricing
