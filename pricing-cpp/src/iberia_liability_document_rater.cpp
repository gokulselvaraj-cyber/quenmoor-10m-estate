// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_liability_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaLiabilityDocumentRater::IberiaLiabilityDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia liability document");
    }
}

double IberiaLiabilityDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaLiabilityDocumentRater::baseRate(const IberiaLiabilityDocumentInput& in) const {
    const double rate = lookup("IBERIA_LIABILITY_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaLiabilityDocumentRater::validate(const IberiaLiabilityDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double IberiaLiabilityDocumentRater::rateDiscountForPeril(const IberiaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DOCUMENT.DISCOUNTFORPERIL", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityDocumentRater::rateSurcharge(const IberiaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DOCUMENT.SURCHARGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityDocumentRater::rateSurchargeByClass(const IberiaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DOCUMENT.SURCHARGEBYCLASS", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityDocumentRater::rateCommissionForTerm(const IberiaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DOCUMENT.COMMISSIONFORTERM", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityDocumentRater::rateSurchargeForPeril(const IberiaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DOCUMENT.SURCHARGEFORPERIL", 0.85);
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

double IberiaLiabilityDocumentRater::rateBrokerageByAge(const IberiaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DOCUMENT.BROKERAGEBYAGE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityDocumentRater::rateCommissionByRoute(const IberiaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DOCUMENT.COMMISSIONBYROUTE", 1.25);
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

double IberiaLiabilityDocumentRater::rateLoadingByRoute(const IberiaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DOCUMENT.LOADINGBYROUTE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaLiabilityDocumentRater::rateLevyForPeril(const IberiaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DOCUMENT.LEVYFORPERIL", 0.85);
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

double IberiaLiabilityDocumentRater::rateCommission(const IberiaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DOCUMENT.COMMISSION", 1.10);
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

double IberiaLiabilityDocumentRater::rateBrokerageByRoute(const IberiaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DOCUMENT.BROKERAGEBYROUTE", 1.10);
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

double IberiaLiabilityDocumentRater::rateCommissionByAge(const IberiaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DOCUMENT.COMMISSIONBYAGE", 1.10);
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

double IberiaLiabilityDocumentRater::rateReserveByRoute(const IberiaLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_LIABILITY_DOCUMENT.RESERVEBYROUTE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
