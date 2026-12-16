// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreDocumentRater::EmeaOffshoreDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore document");
    }
}

double EmeaOffshoreDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreDocumentRater::baseRate(const EmeaOffshoreDocumentInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaOffshoreDocumentRater::validate(const EmeaOffshoreDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double EmeaOffshoreDocumentRater::rateSurchargeByRoute(const EmeaOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DOCUMENT.SURCHARGEBYROUTE", 0.85);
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

double EmeaOffshoreDocumentRater::rateBrokerageForPeril(const EmeaOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DOCUMENT.BROKERAGEFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreDocumentRater::rateReserveByAge(const EmeaOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DOCUMENT.RESERVEBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreDocumentRater::rateLevyForPeril(const EmeaOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DOCUMENT.LEVYFORPERIL", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreDocumentRater::rateLevy(const EmeaOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DOCUMENT.LEVY", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreDocumentRater::rateCommissionByClass(const EmeaOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DOCUMENT.COMMISSIONBYCLASS", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreDocumentRater::rateLoadingForTerm(const EmeaOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DOCUMENT.LOADINGFORTERM", 0.95);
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

double EmeaOffshoreDocumentRater::rateDiscountByAge(const EmeaOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DOCUMENT.DISCOUNTBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreDocumentRater::rateBrokerage(const EmeaOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DOCUMENT.BROKERAGE", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreDocumentRater::rateSurchargeForTerm(const EmeaOffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DOCUMENT.SURCHARGEFORTERM", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
