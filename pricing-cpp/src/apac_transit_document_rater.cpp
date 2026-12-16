// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitDocumentRater::ApacTransitDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit document");
    }
}

double ApacTransitDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitDocumentRater::baseRate(const ApacTransitDocumentInput& in) const {
    const double rate = lookup("APAC_TRANSIT_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacTransitDocumentRater::validate(const ApacTransitDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacTransitDocumentRater::rateLevyByClass(const ApacTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DOCUMENT.LEVYBYCLASS", 0.85);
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

double ApacTransitDocumentRater::rateLevyByAge(const ApacTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DOCUMENT.LEVYBYAGE", 0.85);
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

double ApacTransitDocumentRater::rateSurchargeForPeril(const ApacTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DOCUMENT.SURCHARGEFORPERIL", 1.10);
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

double ApacTransitDocumentRater::rateDiscount(const ApacTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DOCUMENT.DISCOUNT", 0.85);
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

double ApacTransitDocumentRater::rateReserveByRoute(const ApacTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DOCUMENT.RESERVEBYROUTE", 1.25);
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

double ApacTransitDocumentRater::rateReserve(const ApacTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DOCUMENT.RESERVE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitDocumentRater::rateBrokerageByAge(const ApacTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DOCUMENT.BROKERAGEBYAGE", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitDocumentRater::rateDiscountForPeril(const ApacTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DOCUMENT.DISCOUNTFORPERIL", 0.85);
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

double ApacTransitDocumentRater::rateDiscountByRoute(const ApacTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_DOCUMENT.DISCOUNTBYROUTE", 1.25);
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

}  // namespace qnm::pricing
