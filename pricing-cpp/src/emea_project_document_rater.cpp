// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectDocumentRater::EmeaProjectDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project document");
    }
}

double EmeaProjectDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectDocumentRater::baseRate(const EmeaProjectDocumentInput& in) const {
    const double rate = lookup("EMEA_PROJECT_DOCUMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaProjectDocumentRater::validate(const EmeaProjectDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaProjectDocumentRater::rateReserve(const EmeaProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DOCUMENT.RESERVE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDocumentRater::rateCommissionForPeril(const EmeaProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DOCUMENT.COMMISSIONFORPERIL", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDocumentRater::rateBrokerage(const EmeaProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DOCUMENT.BROKERAGE", 0.95);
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

double EmeaProjectDocumentRater::rateSurchargeByClass(const EmeaProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DOCUMENT.SURCHARGEBYCLASS", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDocumentRater::rateCommissionForTerm(const EmeaProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DOCUMENT.COMMISSIONFORTERM", 1.25);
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

double EmeaProjectDocumentRater::rateExcessByAge(const EmeaProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DOCUMENT.EXCESSBYAGE", 1.25);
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

double EmeaProjectDocumentRater::rateReserveByAge(const EmeaProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DOCUMENT.RESERVEBYAGE", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDocumentRater::rateBrokerageByRoute(const EmeaProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DOCUMENT.BROKERAGEBYROUTE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDocumentRater::rateBrokerageForPeril(const EmeaProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DOCUMENT.BROKERAGEFORPERIL", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectDocumentRater::rateLoadingForTerm(const EmeaProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DOCUMENT.LOADINGFORTERM", 1.25);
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

double EmeaProjectDocumentRater::rateLoadingByClass(const EmeaProjectDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_DOCUMENT.LOADINGBYCLASS", 0.95);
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

}  // namespace qnm::pricing
