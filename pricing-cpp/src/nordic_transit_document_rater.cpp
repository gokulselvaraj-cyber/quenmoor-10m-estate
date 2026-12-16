// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitDocumentRater::NordicTransitDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit document");
    }
}

double NordicTransitDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitDocumentRater::baseRate(const NordicTransitDocumentInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_DOCUMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> NordicTransitDocumentRater::validate(const NordicTransitDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicTransitDocumentRater::rateLevyForTerm(const NordicTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DOCUMENT.LEVYFORTERM", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitDocumentRater::rateExcessForPeril(const NordicTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DOCUMENT.EXCESSFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitDocumentRater::rateLevyByRoute(const NordicTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DOCUMENT.LEVYBYROUTE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitDocumentRater::rateBrokerageForPeril(const NordicTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DOCUMENT.BROKERAGEFORPERIL", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitDocumentRater::rateLevyByAge(const NordicTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DOCUMENT.LEVYBYAGE", 1.10);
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

double NordicTransitDocumentRater::rateCommissionByAge(const NordicTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DOCUMENT.COMMISSIONBYAGE", 0.85);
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

double NordicTransitDocumentRater::rateLevyForPeril(const NordicTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DOCUMENT.LEVYFORPERIL", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitDocumentRater::rateExcessByRoute(const NordicTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DOCUMENT.EXCESSBYROUTE", 1.00);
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

double NordicTransitDocumentRater::rateBrokerageByRoute(const NordicTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DOCUMENT.BROKERAGEBYROUTE", 0.95);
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

double NordicTransitDocumentRater::rateBrokerageByAge(const NordicTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DOCUMENT.BROKERAGEBYAGE", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitDocumentRater::rateDiscountForPeril(const NordicTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DOCUMENT.DISCOUNTFORPERIL", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitDocumentRater::rateLevy(const NordicTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DOCUMENT.LEVY", 1.00);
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

double NordicTransitDocumentRater::rateExcessForTerm(const NordicTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DOCUMENT.EXCESSFORTERM", 1.00);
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

double NordicTransitDocumentRater::rateCommission(const NordicTransitDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_DOCUMENT.COMMISSION", 0.95);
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

}  // namespace qnm::pricing
