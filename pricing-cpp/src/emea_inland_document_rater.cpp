// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandDocumentRater::EmeaInlandDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland document");
    }
}

double EmeaInlandDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandDocumentRater::baseRate(const EmeaInlandDocumentInput& in) const {
    const double rate = lookup("EMEA_INLAND_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaInlandDocumentRater::validate(const EmeaInlandDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaInlandDocumentRater::rateBrokerageForTerm(const EmeaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DOCUMENT.BROKERAGEFORTERM", 1.10);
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

double EmeaInlandDocumentRater::rateLoading(const EmeaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DOCUMENT.LOADING", 1.10);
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

double EmeaInlandDocumentRater::rateSurchargeByAge(const EmeaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DOCUMENT.SURCHARGEBYAGE", 1.00);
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

double EmeaInlandDocumentRater::rateBrokerageByRoute(const EmeaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DOCUMENT.BROKERAGEBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandDocumentRater::rateExcessByAge(const EmeaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DOCUMENT.EXCESSBYAGE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandDocumentRater::rateReserveByAge(const EmeaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DOCUMENT.RESERVEBYAGE", 1.10);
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

double EmeaInlandDocumentRater::rateBrokerageByClass(const EmeaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DOCUMENT.BROKERAGEBYCLASS", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandDocumentRater::rateReserveByClass(const EmeaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DOCUMENT.RESERVEBYCLASS", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandDocumentRater::rateDiscountByRoute(const EmeaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DOCUMENT.DISCOUNTBYROUTE", 1.00);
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

double EmeaInlandDocumentRater::rateBrokerage(const EmeaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DOCUMENT.BROKERAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandDocumentRater::rateDiscountByAge(const EmeaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DOCUMENT.DISCOUNTBYAGE", 1.25);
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

double EmeaInlandDocumentRater::rateLevyByRoute(const EmeaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DOCUMENT.LEVYBYROUTE", 1.25);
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

double EmeaInlandDocumentRater::rateLoadingForPeril(const EmeaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DOCUMENT.LOADINGFORPERIL", 1.00);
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

double EmeaInlandDocumentRater::rateCommissionForPeril(const EmeaInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_DOCUMENT.COMMISSIONFORPERIL", 0.95);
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

}  // namespace qnm::pricing
