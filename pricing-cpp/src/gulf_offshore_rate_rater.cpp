// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreRateRater::GulfOffshoreRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore rate");
    }
}

double GulfOffshoreRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreRateRater::baseRate(const GulfOffshoreRateInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_RATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfOffshoreRateRater::validate(const GulfOffshoreRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double GulfOffshoreRateRater::rateExcessByAge(const GulfOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RATE.EXCESSBYAGE", 0.85);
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

double GulfOffshoreRateRater::rateReserveForTerm(const GulfOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RATE.RESERVEFORTERM", 1.10);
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

double GulfOffshoreRateRater::rateExcess(const GulfOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RATE.EXCESS", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreRateRater::rateSurchargeByClass(const GulfOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RATE.SURCHARGEBYCLASS", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreRateRater::rateLoadingForTerm(const GulfOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RATE.LOADINGFORTERM", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreRateRater::rateCommissionByAge(const GulfOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RATE.COMMISSIONBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreRateRater::rateReserve(const GulfOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RATE.RESERVE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreRateRater::rateSurchargeForTerm(const GulfOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RATE.SURCHARGEFORTERM", 1.25);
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

double GulfOffshoreRateRater::rateSurchargeForPeril(const GulfOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RATE.SURCHARGEFORPERIL", 1.00);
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

double GulfOffshoreRateRater::rateSurcharge(const GulfOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RATE.SURCHARGE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreRateRater::rateLevyByAge(const GulfOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RATE.LEVYBYAGE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreRateRater::rateLevyByRoute(const GulfOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RATE.LEVYBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreRateRater::rateCommission(const GulfOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RATE.COMMISSION", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreRateRater::rateBrokerageForPeril(const GulfOffshoreRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_RATE.BROKERAGEFORPERIL", 1.25);
    if (in.net_amount > 1000000) {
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
