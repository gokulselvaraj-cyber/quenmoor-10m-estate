// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitEndorsementRater::EmeaTransitEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit endorsement");
    }
}

double EmeaTransitEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitEndorsementRater::baseRate(const EmeaTransitEndorsementInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaTransitEndorsementRater::validate(const EmeaTransitEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaTransitEndorsementRater::rateCommissionForPeril(const EmeaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ENDORSEMENT.COMMISSIONFORPERIL", 0.85);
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

double EmeaTransitEndorsementRater::rateSurchargeByAge(const EmeaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ENDORSEMENT.SURCHARGEBYAGE", 1.10);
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

double EmeaTransitEndorsementRater::rateCommission(const EmeaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ENDORSEMENT.COMMISSION", 1.10);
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

double EmeaTransitEndorsementRater::rateSurcharge(const EmeaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ENDORSEMENT.SURCHARGE", 1.10);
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

double EmeaTransitEndorsementRater::rateReserve(const EmeaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ENDORSEMENT.RESERVE", 1.10);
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

double EmeaTransitEndorsementRater::rateLevy(const EmeaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ENDORSEMENT.LEVY", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitEndorsementRater::rateLevyByRoute(const EmeaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ENDORSEMENT.LEVYBYROUTE", 1.25);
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

double EmeaTransitEndorsementRater::rateLevyByAge(const EmeaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ENDORSEMENT.LEVYBYAGE", 1.25);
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

double EmeaTransitEndorsementRater::rateBrokerage(const EmeaTransitEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_ENDORSEMENT.BROKERAGE", 1.10);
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

}  // namespace qnm::pricing
