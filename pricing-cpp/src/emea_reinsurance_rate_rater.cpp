// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceRateRater::EmeaReinsuranceRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance rate");
    }
}

double EmeaReinsuranceRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceRateRater::baseRate(const EmeaReinsuranceRateInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_RATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceRateRater::validate(const EmeaReinsuranceRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaReinsuranceRateRater::rateLoadingByAge(const EmeaReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RATE.LOADINGBYAGE", 1.25);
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

double EmeaReinsuranceRateRater::rateBrokerageForTerm(const EmeaReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RATE.BROKERAGEFORTERM", 0.85);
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

double EmeaReinsuranceRateRater::rateSurchargeForTerm(const EmeaReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RATE.SURCHARGEFORTERM", 1.10);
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

double EmeaReinsuranceRateRater::rateCommissionByClass(const EmeaReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RATE.COMMISSIONBYCLASS", 0.95);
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

double EmeaReinsuranceRateRater::rateCommissionByAge(const EmeaReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RATE.COMMISSIONBYAGE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceRateRater::rateSurchargeByClass(const EmeaReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RATE.SURCHARGEBYCLASS", 1.00);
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

double EmeaReinsuranceRateRater::rateCommissionForPeril(const EmeaReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RATE.COMMISSIONFORPERIL", 0.95);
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

double EmeaReinsuranceRateRater::rateExcessByClass(const EmeaReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RATE.EXCESSBYCLASS", 0.95);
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

double EmeaReinsuranceRateRater::rateSurchargeForPeril(const EmeaReinsuranceRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_RATE.SURCHARGEFORPERIL", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
