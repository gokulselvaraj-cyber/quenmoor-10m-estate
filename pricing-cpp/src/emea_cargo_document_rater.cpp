// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoDocumentRater::EmeaCargoDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo document");
    }
}

double EmeaCargoDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoDocumentRater::baseRate(const EmeaCargoDocumentInput& in) const {
    const double rate = lookup("EMEA_CARGO_DOCUMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaCargoDocumentRater::validate(const EmeaCargoDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaCargoDocumentRater::rateDiscount(const EmeaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_DOCUMENT.DISCOUNT", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoDocumentRater::rateSurcharge(const EmeaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_DOCUMENT.SURCHARGE", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoDocumentRater::rateExcessForTerm(const EmeaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_DOCUMENT.EXCESSFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoDocumentRater::rateLoading(const EmeaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_DOCUMENT.LOADING", 1.10);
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

double EmeaCargoDocumentRater::rateSurchargeByRoute(const EmeaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_DOCUMENT.SURCHARGEBYROUTE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoDocumentRater::rateCommissionByAge(const EmeaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_DOCUMENT.COMMISSIONBYAGE", 1.00);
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

double EmeaCargoDocumentRater::rateExcessByRoute(const EmeaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_DOCUMENT.EXCESSBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoDocumentRater::rateLoadingForPeril(const EmeaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_DOCUMENT.LOADINGFORPERIL", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoDocumentRater::rateSurchargeByClass(const EmeaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_DOCUMENT.SURCHARGEBYCLASS", 1.10);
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

double EmeaCargoDocumentRater::rateReserve(const EmeaCargoDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_DOCUMENT.RESERVE", 1.25);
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

}  // namespace qnm::pricing
