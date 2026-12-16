// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageBordereauRater::AmerStorageBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage bordereau");
    }
}

double AmerStorageBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageBordereauRater::baseRate(const AmerStorageBordereauInput& in) const {
    const double rate = lookup("AMER_STORAGE_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerStorageBordereauRater::validate(const AmerStorageBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerStorageBordereauRater::rateReserve(const AmerStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BORDEREAU.RESERVE", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageBordereauRater::rateBrokerageForPeril(const AmerStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BORDEREAU.BROKERAGEFORPERIL", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageBordereauRater::rateLoadingByRoute(const AmerStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BORDEREAU.LOADINGBYROUTE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageBordereauRater::rateCommissionByAge(const AmerStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BORDEREAU.COMMISSIONBYAGE", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageBordereauRater::rateExcessByClass(const AmerStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BORDEREAU.EXCESSBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageBordereauRater::rateSurcharge(const AmerStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BORDEREAU.SURCHARGE", 1.10);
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

double AmerStorageBordereauRater::rateReserveForTerm(const AmerStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BORDEREAU.RESERVEFORTERM", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageBordereauRater::rateLevy(const AmerStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BORDEREAU.LEVY", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageBordereauRater::rateCommissionForTerm(const AmerStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BORDEREAU.COMMISSIONFORTERM", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageBordereauRater::rateSurchargeByClass(const AmerStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BORDEREAU.SURCHARGEBYCLASS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageBordereauRater::rateBrokerageForTerm(const AmerStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BORDEREAU.BROKERAGEFORTERM", 1.25);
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

double AmerStorageBordereauRater::rateCommissionForPeril(const AmerStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BORDEREAU.COMMISSIONFORPERIL", 1.10);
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

double AmerStorageBordereauRater::rateSurchargeForTerm(const AmerStorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_BORDEREAU.SURCHARGEFORTERM", 1.10);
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
