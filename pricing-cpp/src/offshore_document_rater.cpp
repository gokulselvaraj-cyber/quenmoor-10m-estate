// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreDocumentRater::OffshoreDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore document");
    }
}

double OffshoreDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreDocumentRater::baseRate(const OffshoreDocumentInput& in) const {
    const double rate = lookup("OFFSHORE_DOCUMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> OffshoreDocumentRater::validate(const OffshoreDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double OffshoreDocumentRater::rateExcessForTerm(const OffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DOCUMENT.EXCESSFORTERM", 1.00);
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

double OffshoreDocumentRater::rateCommissionByClass(const OffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DOCUMENT.COMMISSIONBYCLASS", 1.00);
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

double OffshoreDocumentRater::rateExcessByAge(const OffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DOCUMENT.EXCESSBYAGE", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDocumentRater::rateReserve(const OffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DOCUMENT.RESERVE", 1.25);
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

double OffshoreDocumentRater::rateSurchargeByRoute(const OffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DOCUMENT.SURCHARGEBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDocumentRater::rateDiscountForTerm(const OffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DOCUMENT.DISCOUNTFORTERM", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDocumentRater::rateSurcharge(const OffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DOCUMENT.SURCHARGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDocumentRater::rateExcess(const OffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DOCUMENT.EXCESS", 0.95);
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

double OffshoreDocumentRater::rateCommissionByRoute(const OffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DOCUMENT.COMMISSIONBYROUTE", 0.85);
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

double OffshoreDocumentRater::rateBrokerageForTerm(const OffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DOCUMENT.BROKERAGEFORTERM", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDocumentRater::rateBrokerageForPeril(const OffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DOCUMENT.BROKERAGEFORPERIL", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDocumentRater::rateBrokerageByRoute(const OffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DOCUMENT.BROKERAGEBYROUTE", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDocumentRater::rateDiscountByClass(const OffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DOCUMENT.DISCOUNTBYCLASS", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDocumentRater::rateDiscountForPeril(const OffshoreDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DOCUMENT.DISCOUNTFORPERIL", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
