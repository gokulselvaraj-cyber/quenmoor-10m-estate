// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitEndorsementRater::NordicTransitEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit endorsement");
    }
}

double NordicTransitEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitEndorsementRater::baseRate(const NordicTransitEndorsementInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> NordicTransitEndorsementRater::validate(const NordicTransitEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double NordicTransitEndorsementRater::rateLoadingForPeril(const NordicTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ENDORSEMENT.LOADINGFORPERIL", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitEndorsementRater::rateSurcharge(const NordicTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ENDORSEMENT.SURCHARGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitEndorsementRater::rateBrokerageByClass(const NordicTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ENDORSEMENT.BROKERAGEBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitEndorsementRater::rateLevyByClass(const NordicTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ENDORSEMENT.LEVYBYCLASS", 1.00);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitEndorsementRater::rateBrokerageByRoute(const NordicTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ENDORSEMENT.BROKERAGEBYROUTE", 1.25);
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

double NordicTransitEndorsementRater::rateSurchargeForTerm(const NordicTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ENDORSEMENT.SURCHARGEFORTERM", 1.00);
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

double NordicTransitEndorsementRater::rateLevy(const NordicTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ENDORSEMENT.LEVY", 1.10);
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

double NordicTransitEndorsementRater::rateCommissionForPeril(const NordicTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ENDORSEMENT.COMMISSIONFORPERIL", 1.25);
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

double NordicTransitEndorsementRater::rateDiscountByAge(const NordicTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_ENDORSEMENT.DISCOUNTBYAGE", 0.85);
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

}  // namespace qnm::pricing
