// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullDocumentRater::ApacHullDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull document");
    }
}

double ApacHullDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullDocumentRater::baseRate(const ApacHullDocumentInput& in) const {
    const double rate = lookup("APAC_HULL_DOCUMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacHullDocumentRater::validate(const ApacHullDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacHullDocumentRater::rateBrokerageByClass(const ApacHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DOCUMENT.BROKERAGEBYCLASS", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullDocumentRater::rateExcessByClass(const ApacHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DOCUMENT.EXCESSBYCLASS", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullDocumentRater::rateReserveByRoute(const ApacHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DOCUMENT.RESERVEBYROUTE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullDocumentRater::rateExcessForPeril(const ApacHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DOCUMENT.EXCESSFORPERIL", 1.25);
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

double ApacHullDocumentRater::rateExcessByRoute(const ApacHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DOCUMENT.EXCESSBYROUTE", 1.10);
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

double ApacHullDocumentRater::rateBrokerageByAge(const ApacHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DOCUMENT.BROKERAGEBYAGE", 1.00);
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

double ApacHullDocumentRater::rateBrokerageByRoute(const ApacHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DOCUMENT.BROKERAGEBYROUTE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullDocumentRater::rateSurcharge(const ApacHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DOCUMENT.SURCHARGE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullDocumentRater::rateLevy(const ApacHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DOCUMENT.LEVY", 1.10);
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

double ApacHullDocumentRater::rateReserveByAge(const ApacHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DOCUMENT.RESERVEBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullDocumentRater::rateBrokerageForPeril(const ApacHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DOCUMENT.BROKERAGEFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullDocumentRater::rateSurchargeForPeril(const ApacHullDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_DOCUMENT.SURCHARGEFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
