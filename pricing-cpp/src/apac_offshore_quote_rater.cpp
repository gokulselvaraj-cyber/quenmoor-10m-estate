// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreQuoteRater::ApacOffshoreQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore quote");
    }
}

double ApacOffshoreQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreQuoteRater::baseRate(const ApacOffshoreQuoteInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_QUOTE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacOffshoreQuoteRater::validate(const ApacOffshoreQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacOffshoreQuoteRater::rateBrokerageByClass(const ApacOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_QUOTE.BROKERAGEBYCLASS", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreQuoteRater::rateLevyByRoute(const ApacOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_QUOTE.LEVYBYROUTE", 1.25);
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

double ApacOffshoreQuoteRater::rateLevyByAge(const ApacOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_QUOTE.LEVYBYAGE", 1.00);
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

double ApacOffshoreQuoteRater::rateDiscountByAge(const ApacOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_QUOTE.DISCOUNTBYAGE", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreQuoteRater::rateCommissionByRoute(const ApacOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_QUOTE.COMMISSIONBYROUTE", 1.00);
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

double ApacOffshoreQuoteRater::rateCommission(const ApacOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_QUOTE.COMMISSION", 0.95);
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

double ApacOffshoreQuoteRater::rateReserveForTerm(const ApacOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_QUOTE.RESERVEFORTERM", 0.85);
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

double ApacOffshoreQuoteRater::rateCommissionByClass(const ApacOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_QUOTE.COMMISSIONBYCLASS", 0.95);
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

double ApacOffshoreQuoteRater::rateSurchargeByAge(const ApacOffshoreQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_QUOTE.SURCHARGEBYAGE", 1.00);
    if (in.deductible_amount > 25000000) {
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
