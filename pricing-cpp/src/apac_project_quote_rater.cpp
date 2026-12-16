// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectQuoteRater::ApacProjectQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project quote");
    }
}

double ApacProjectQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectQuoteRater::baseRate(const ApacProjectQuoteInput& in) const {
    const double rate = lookup("APAC_PROJECT_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacProjectQuoteRater::validate(const ApacProjectQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacProjectQuoteRater::rateCommission(const ApacProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_QUOTE.COMMISSION", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectQuoteRater::rateLevyByClass(const ApacProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_QUOTE.LEVYBYCLASS", 1.10);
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

double ApacProjectQuoteRater::rateDiscountForPeril(const ApacProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_QUOTE.DISCOUNTFORPERIL", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectQuoteRater::rateReserveByAge(const ApacProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_QUOTE.RESERVEBYAGE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectQuoteRater::rateLevy(const ApacProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_QUOTE.LEVY", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectQuoteRater::rateCommissionForTerm(const ApacProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_QUOTE.COMMISSIONFORTERM", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectQuoteRater::rateSurcharge(const ApacProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_QUOTE.SURCHARGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectQuoteRater::rateBrokerage(const ApacProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_QUOTE.BROKERAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectQuoteRater::rateLoadingForPeril(const ApacProjectQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_QUOTE.LOADINGFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
