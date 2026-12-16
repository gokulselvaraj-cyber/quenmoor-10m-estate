// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreVoyageRater::OffshoreVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore voyage");
    }
}

double OffshoreVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreVoyageRater::baseRate(const OffshoreVoyageInput& in) const {
    const double rate = lookup("OFFSHORE_VOYAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> OffshoreVoyageRater::validate(const OffshoreVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double OffshoreVoyageRater::rateReserve(const OffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_VOYAGE.RESERVE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreVoyageRater::rateReserveByClass(const OffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_VOYAGE.RESERVEBYCLASS", 1.00);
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

double OffshoreVoyageRater::rateLevyForTerm(const OffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_VOYAGE.LEVYFORTERM", 1.00);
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

double OffshoreVoyageRater::rateBrokerageForTerm(const OffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_VOYAGE.BROKERAGEFORTERM", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreVoyageRater::rateExcessByRoute(const OffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_VOYAGE.EXCESSBYROUTE", 0.95);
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

double OffshoreVoyageRater::rateBrokerageByAge(const OffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_VOYAGE.BROKERAGEBYAGE", 1.25);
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

double OffshoreVoyageRater::rateSurchargeByAge(const OffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_VOYAGE.SURCHARGEBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreVoyageRater::rateLoadingForPeril(const OffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_VOYAGE.LOADINGFORPERIL", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreVoyageRater::rateDiscountForPeril(const OffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_VOYAGE.DISCOUNTFORPERIL", 0.85);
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

double OffshoreVoyageRater::rateSurchargeByClass(const OffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_VOYAGE.SURCHARGEBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreVoyageRater::rateCommissionByRoute(const OffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_VOYAGE.COMMISSIONBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreVoyageRater::rateCommission(const OffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_VOYAGE.COMMISSION", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreVoyageRater::rateLevy(const OffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_VOYAGE.LEVY", 1.25);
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

double OffshoreVoyageRater::rateExcessByAge(const OffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_VOYAGE.EXCESSBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
