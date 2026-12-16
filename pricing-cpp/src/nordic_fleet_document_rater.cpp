// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetDocumentRater::NordicFleetDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet document");
    }
}

double NordicFleetDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetDocumentRater::baseRate(const NordicFleetDocumentInput& in) const {
    const double rate = lookup("NORDIC_FLEET_DOCUMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> NordicFleetDocumentRater::validate(const NordicFleetDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double NordicFleetDocumentRater::rateReserveByClass(const NordicFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DOCUMENT.RESERVEBYCLASS", 0.85);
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

double NordicFleetDocumentRater::rateCommissionForTerm(const NordicFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DOCUMENT.COMMISSIONFORTERM", 1.25);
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

double NordicFleetDocumentRater::rateLevyForPeril(const NordicFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DOCUMENT.LEVYFORPERIL", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDocumentRater::rateReserveByAge(const NordicFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DOCUMENT.RESERVEBYAGE", 0.85);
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

double NordicFleetDocumentRater::rateLoadingForTerm(const NordicFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DOCUMENT.LOADINGFORTERM", 1.00);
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

double NordicFleetDocumentRater::rateCommission(const NordicFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DOCUMENT.COMMISSION", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDocumentRater::rateSurchargeByRoute(const NordicFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DOCUMENT.SURCHARGEBYROUTE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDocumentRater::rateLoadingByAge(const NordicFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DOCUMENT.LOADINGBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDocumentRater::rateLevyForTerm(const NordicFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DOCUMENT.LEVYFORTERM", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDocumentRater::rateReserveForPeril(const NordicFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DOCUMENT.RESERVEFORPERIL", 0.85);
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

double NordicFleetDocumentRater::rateLoading(const NordicFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DOCUMENT.LOADING", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetDocumentRater::rateExcessForTerm(const NordicFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DOCUMENT.EXCESSFORTERM", 1.00);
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

double NordicFleetDocumentRater::rateReserveForTerm(const NordicFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DOCUMENT.RESERVEFORTERM", 0.85);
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

double NordicFleetDocumentRater::rateCommissionByClass(const NordicFleetDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_DOCUMENT.COMMISSIONBYCLASS", 1.10);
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
