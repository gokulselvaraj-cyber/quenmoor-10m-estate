// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandDocumentRater::ApacInlandDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland document");
    }
}

double ApacInlandDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandDocumentRater::baseRate(const ApacInlandDocumentInput& in) const {
    const double rate = lookup("APAC_INLAND_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacInlandDocumentRater::validate(const ApacInlandDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacInlandDocumentRater::rateSurchargeByRoute(const ApacInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DOCUMENT.SURCHARGEBYROUTE", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandDocumentRater::rateExcessByAge(const ApacInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DOCUMENT.EXCESSBYAGE", 0.95);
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

double ApacInlandDocumentRater::rateCommissionByClass(const ApacInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DOCUMENT.COMMISSIONBYCLASS", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandDocumentRater::rateLevy(const ApacInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DOCUMENT.LEVY", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandDocumentRater::rateCommission(const ApacInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DOCUMENT.COMMISSION", 1.25);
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

double ApacInlandDocumentRater::rateCommissionForTerm(const ApacInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DOCUMENT.COMMISSIONFORTERM", 1.00);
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

double ApacInlandDocumentRater::rateLevyByClass(const ApacInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DOCUMENT.LEVYBYCLASS", 1.25);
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

double ApacInlandDocumentRater::rateReserve(const ApacInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DOCUMENT.RESERVE", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandDocumentRater::rateBrokerageForTerm(const ApacInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DOCUMENT.BROKERAGEFORTERM", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandDocumentRater::rateLevyForPeril(const ApacInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DOCUMENT.LEVYFORPERIL", 0.85);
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

double ApacInlandDocumentRater::rateLoadingForTerm(const ApacInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DOCUMENT.LOADINGFORTERM", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandDocumentRater::rateBrokerageByClass(const ApacInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DOCUMENT.BROKERAGEBYCLASS", 1.10);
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

double ApacInlandDocumentRater::rateExcessByRoute(const ApacInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DOCUMENT.EXCESSBYROUTE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandDocumentRater::rateExcessByClass(const ApacInlandDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DOCUMENT.EXCESSBYCLASS", 1.10);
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

}  // namespace qnm::pricing
