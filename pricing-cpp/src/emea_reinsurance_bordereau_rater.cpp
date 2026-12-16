// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceBordereauRater::EmeaReinsuranceBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance bordereau");
    }
}

double EmeaReinsuranceBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceBordereauRater::baseRate(const EmeaReinsuranceBordereauInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> EmeaReinsuranceBordereauRater::validate(const EmeaReinsuranceBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double EmeaReinsuranceBordereauRater::rateSurchargeForTerm(const EmeaReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BORDEREAU.SURCHARGEFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceBordereauRater::rateCommissionByClass(const EmeaReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BORDEREAU.COMMISSIONBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceBordereauRater::rateExcessByClass(const EmeaReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BORDEREAU.EXCESSBYCLASS", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceBordereauRater::rateReserveByRoute(const EmeaReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BORDEREAU.RESERVEBYROUTE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceBordereauRater::rateCommissionByAge(const EmeaReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BORDEREAU.COMMISSIONBYAGE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceBordereauRater::rateCommissionForTerm(const EmeaReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BORDEREAU.COMMISSIONFORTERM", 0.85);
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

double EmeaReinsuranceBordereauRater::rateLevyByClass(const EmeaReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BORDEREAU.LEVYBYCLASS", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceBordereauRater::rateCommissionForPeril(const EmeaReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BORDEREAU.COMMISSIONFORPERIL", 1.25);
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

double EmeaReinsuranceBordereauRater::rateLoading(const EmeaReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BORDEREAU.LOADING", 1.25);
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

}  // namespace qnm::pricing
