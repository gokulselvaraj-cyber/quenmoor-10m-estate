// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityDocumentRater::ApacLiabilityDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability document");
    }
}

double ApacLiabilityDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityDocumentRater::baseRate(const ApacLiabilityDocumentInput& in) const {
    const double rate = lookup("APAC_LIABILITY_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacLiabilityDocumentRater::validate(const ApacLiabilityDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacLiabilityDocumentRater::rateDiscountByAge(const ApacLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DOCUMENT.DISCOUNTBYAGE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDocumentRater::rateReserveForPeril(const ApacLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DOCUMENT.RESERVEFORPERIL", 0.85);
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

double ApacLiabilityDocumentRater::rateCommissionByRoute(const ApacLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DOCUMENT.COMMISSIONBYROUTE", 0.85);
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

double ApacLiabilityDocumentRater::rateSurchargeForPeril(const ApacLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DOCUMENT.SURCHARGEFORPERIL", 1.00);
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

double ApacLiabilityDocumentRater::rateExcess(const ApacLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DOCUMENT.EXCESS", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDocumentRater::rateDiscountForTerm(const ApacLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DOCUMENT.DISCOUNTFORTERM", 0.85);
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

double ApacLiabilityDocumentRater::rateExcessByRoute(const ApacLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DOCUMENT.EXCESSBYROUTE", 0.95);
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

double ApacLiabilityDocumentRater::rateLevyByAge(const ApacLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DOCUMENT.LEVYBYAGE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDocumentRater::rateSurchargeByClass(const ApacLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DOCUMENT.SURCHARGEBYCLASS", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityDocumentRater::rateReserveByClass(const ApacLiabilityDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_DOCUMENT.RESERVEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
