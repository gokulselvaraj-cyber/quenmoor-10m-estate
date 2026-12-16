// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreBordereauRater::EmeaOffshoreBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore bordereau");
    }
}

double EmeaOffshoreBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreBordereauRater::baseRate(const EmeaOffshoreBordereauInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_BORDEREAU.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaOffshoreBordereauRater::validate(const EmeaOffshoreBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double EmeaOffshoreBordereauRater::rateLoading(const EmeaOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BORDEREAU.LOADING", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBordereauRater::rateDiscountForPeril(const EmeaOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BORDEREAU.DISCOUNTFORPERIL", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBordereauRater::rateExcessByRoute(const EmeaOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BORDEREAU.EXCESSBYROUTE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBordereauRater::rateReserveForPeril(const EmeaOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BORDEREAU.RESERVEFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBordereauRater::rateReserveByClass(const EmeaOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BORDEREAU.RESERVEBYCLASS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBordereauRater::rateExcessForPeril(const EmeaOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BORDEREAU.EXCESSFORPERIL", 0.85);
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

double EmeaOffshoreBordereauRater::rateExcess(const EmeaOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BORDEREAU.EXCESS", 0.95);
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

double EmeaOffshoreBordereauRater::rateReserve(const EmeaOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BORDEREAU.RESERVE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBordereauRater::rateSurchargeForPeril(const EmeaOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BORDEREAU.SURCHARGEFORPERIL", 1.25);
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

double EmeaOffshoreBordereauRater::rateDiscountByAge(const EmeaOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BORDEREAU.DISCOUNTBYAGE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBordereauRater::rateBrokerageByRoute(const EmeaOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BORDEREAU.BROKERAGEBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBordereauRater::rateReserveByAge(const EmeaOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BORDEREAU.RESERVEBYAGE", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBordereauRater::rateExcessForTerm(const EmeaOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BORDEREAU.EXCESSFORTERM", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreBordereauRater::rateExcessByAge(const EmeaOffshoreBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_BORDEREAU.EXCESSBYAGE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
