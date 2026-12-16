// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreRetrocessionRater::ApacOffshoreRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore retrocession");
    }
}

double ApacOffshoreRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreRetrocessionRater::baseRate(const ApacOffshoreRetrocessionInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_RETROCESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacOffshoreRetrocessionRater::validate(const ApacOffshoreRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacOffshoreRetrocessionRater::rateReserveByClass(const ApacOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RETROCESSION.RESERVEBYCLASS", 0.95);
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

double ApacOffshoreRetrocessionRater::rateBrokerageByRoute(const ApacOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RETROCESSION.BROKERAGEBYROUTE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRetrocessionRater::rateReserve(const ApacOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RETROCESSION.RESERVE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRetrocessionRater::rateExcess(const ApacOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RETROCESSION.EXCESS", 1.10);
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

double ApacOffshoreRetrocessionRater::rateDiscountForPeril(const ApacOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RETROCESSION.DISCOUNTFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRetrocessionRater::rateCommissionByClass(const ApacOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RETROCESSION.COMMISSIONBYCLASS", 1.00);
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

double ApacOffshoreRetrocessionRater::rateCommissionForTerm(const ApacOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RETROCESSION.COMMISSIONFORTERM", 0.95);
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

double ApacOffshoreRetrocessionRater::rateCommissionByAge(const ApacOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RETROCESSION.COMMISSIONBYAGE", 1.00);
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

double ApacOffshoreRetrocessionRater::rateLoadingByClass(const ApacOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RETROCESSION.LOADINGBYCLASS", 1.25);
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

double ApacOffshoreRetrocessionRater::rateDiscountByRoute(const ApacOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RETROCESSION.DISCOUNTBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRetrocessionRater::rateLevyByClass(const ApacOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RETROCESSION.LEVYBYCLASS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRetrocessionRater::rateLevy(const ApacOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RETROCESSION.LEVY", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRetrocessionRater::rateDiscount(const ApacOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RETROCESSION.DISCOUNT", 1.25);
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

double ApacOffshoreRetrocessionRater::rateReserveForPeril(const ApacOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RETROCESSION.RESERVEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
