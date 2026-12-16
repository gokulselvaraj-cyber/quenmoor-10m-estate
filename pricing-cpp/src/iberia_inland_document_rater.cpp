// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandDocumentRater::IberiaInlandDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland document");
    }
}

double IberiaInlandDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandDocumentRater::baseRate(const IberiaInlandDocumentInput& in) const {
    const double rate = lookup("IBERIA_INLAND_DOCUMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaInlandDocumentRater::validate(const IberiaInlandDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaInlandDocumentRater::rateReserveForPeril(const IberiaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DOCUMENT.RESERVEFORPERIL", 1.00);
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

double IberiaInlandDocumentRater::rateExcessByAge(const IberiaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DOCUMENT.EXCESSBYAGE", 1.10);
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

double IberiaInlandDocumentRater::rateReserveForTerm(const IberiaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DOCUMENT.RESERVEFORTERM", 1.00);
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

double IberiaInlandDocumentRater::rateBrokerageByRoute(const IberiaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DOCUMENT.BROKERAGEBYROUTE", 1.10);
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

double IberiaInlandDocumentRater::rateLoadingByAge(const IberiaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DOCUMENT.LOADINGBYAGE", 1.25);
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

double IberiaInlandDocumentRater::rateSurchargeByClass(const IberiaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DOCUMENT.SURCHARGEBYCLASS", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandDocumentRater::rateCommissionForTerm(const IberiaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DOCUMENT.COMMISSIONFORTERM", 0.85);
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

double IberiaInlandDocumentRater::rateLoading(const IberiaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DOCUMENT.LOADING", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandDocumentRater::rateDiscountForTerm(const IberiaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DOCUMENT.DISCOUNTFORTERM", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandDocumentRater::rateDiscountByClass(const IberiaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DOCUMENT.DISCOUNTBYCLASS", 0.95);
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

double IberiaInlandDocumentRater::rateDiscountByAge(const IberiaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DOCUMENT.DISCOUNTBYAGE", 1.10);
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

double IberiaInlandDocumentRater::rateSurchargeForPeril(const IberiaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_DOCUMENT.SURCHARGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
