// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreDocumentRater::AmerOffshoreDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore document");
    }
}

double AmerOffshoreDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreDocumentRater::baseRate(const AmerOffshoreDocumentInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_DOCUMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerOffshoreDocumentRater::validate(const AmerOffshoreDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double AmerOffshoreDocumentRater::rateCommissionForTerm(const AmerOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DOCUMENT.COMMISSIONFORTERM", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDocumentRater::rateReserveByRoute(const AmerOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DOCUMENT.RESERVEBYROUTE", 1.00);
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

double AmerOffshoreDocumentRater::rateDiscountByClass(const AmerOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DOCUMENT.DISCOUNTBYCLASS", 1.00);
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

double AmerOffshoreDocumentRater::rateReserveForTerm(const AmerOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DOCUMENT.RESERVEFORTERM", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDocumentRater::rateExcessForTerm(const AmerOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DOCUMENT.EXCESSFORTERM", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDocumentRater::rateExcessForPeril(const AmerOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DOCUMENT.EXCESSFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDocumentRater::rateBrokerageForTerm(const AmerOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DOCUMENT.BROKERAGEFORTERM", 1.00);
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

double AmerOffshoreDocumentRater::rateCommission(const AmerOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DOCUMENT.COMMISSION", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDocumentRater::rateLevyForPeril(const AmerOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DOCUMENT.LEVYFORPERIL", 1.25);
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

double AmerOffshoreDocumentRater::rateLoadingForTerm(const AmerOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DOCUMENT.LOADINGFORTERM", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDocumentRater::rateSurcharge(const AmerOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DOCUMENT.SURCHARGE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreDocumentRater::rateExcessByRoute(const AmerOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_DOCUMENT.EXCESSBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
