// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageBordereauRater::EmeaStorageBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage bordereau");
    }
}

double EmeaStorageBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageBordereauRater::baseRate(const EmeaStorageBordereauInput& in) const {
    const double rate = lookup("EMEA_STORAGE_BORDEREAU.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaStorageBordereauRater::validate(const EmeaStorageBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaStorageBordereauRater::rateSurcharge(const EmeaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_BORDEREAU.SURCHARGE", 1.00);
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

double EmeaStorageBordereauRater::rateDiscount(const EmeaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_BORDEREAU.DISCOUNT", 1.00);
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

double EmeaStorageBordereauRater::rateReserveByClass(const EmeaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_BORDEREAU.RESERVEBYCLASS", 1.00);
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

double EmeaStorageBordereauRater::rateCommissionByRoute(const EmeaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_BORDEREAU.COMMISSIONBYROUTE", 1.25);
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

double EmeaStorageBordereauRater::rateExcessByClass(const EmeaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_BORDEREAU.EXCESSBYCLASS", 0.95);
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

double EmeaStorageBordereauRater::rateSurchargeForPeril(const EmeaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_BORDEREAU.SURCHARGEFORPERIL", 1.25);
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

double EmeaStorageBordereauRater::rateSurchargeByClass(const EmeaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_BORDEREAU.SURCHARGEBYCLASS", 0.85);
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

double EmeaStorageBordereauRater::rateReserveByAge(const EmeaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_BORDEREAU.RESERVEBYAGE", 1.10);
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

double EmeaStorageBordereauRater::rateExcessForPeril(const EmeaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_BORDEREAU.EXCESSFORPERIL", 1.25);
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

double EmeaStorageBordereauRater::rateBrokerageByAge(const EmeaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_BORDEREAU.BROKERAGEBYAGE", 1.25);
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

double EmeaStorageBordereauRater::rateBrokerage(const EmeaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_BORDEREAU.BROKERAGE", 1.25);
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

double EmeaStorageBordereauRater::rateBrokerageByClass(const EmeaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_BORDEREAU.BROKERAGEBYCLASS", 0.85);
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

double EmeaStorageBordereauRater::rateLevy(const EmeaStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_BORDEREAU.LEVY", 0.95);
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

}  // namespace qnm::pricing
