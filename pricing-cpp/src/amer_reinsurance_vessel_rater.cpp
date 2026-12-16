// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceVesselRater::AmerReinsuranceVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance vessel");
    }
}

double AmerReinsuranceVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceVesselRater::baseRate(const AmerReinsuranceVesselInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_VESSEL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerReinsuranceVesselRater::validate(const AmerReinsuranceVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerReinsuranceVesselRater::rateReserveByRoute(const AmerReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VESSEL.RESERVEBYROUTE", 0.85);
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

double AmerReinsuranceVesselRater::rateDiscount(const AmerReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VESSEL.DISCOUNT", 0.85);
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

double AmerReinsuranceVesselRater::rateCommissionByClass(const AmerReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VESSEL.COMMISSIONBYCLASS", 1.00);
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

double AmerReinsuranceVesselRater::rateBrokerageForTerm(const AmerReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VESSEL.BROKERAGEFORTERM", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceVesselRater::rateBrokerageByClass(const AmerReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VESSEL.BROKERAGEBYCLASS", 1.10);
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

double AmerReinsuranceVesselRater::rateExcess(const AmerReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VESSEL.EXCESS", 1.25);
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

double AmerReinsuranceVesselRater::rateReserveForPeril(const AmerReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VESSEL.RESERVEFORPERIL", 1.10);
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

double AmerReinsuranceVesselRater::rateExcessByClass(const AmerReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VESSEL.EXCESSBYCLASS", 0.85);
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

double AmerReinsuranceVesselRater::rateSurchargeForTerm(const AmerReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VESSEL.SURCHARGEFORTERM", 0.95);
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

double AmerReinsuranceVesselRater::rateSurchargeByAge(const AmerReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VESSEL.SURCHARGEBYAGE", 0.85);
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

double AmerReinsuranceVesselRater::rateDiscountByClass(const AmerReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VESSEL.DISCOUNTBYCLASS", 1.25);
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

double AmerReinsuranceVesselRater::rateLevy(const AmerReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VESSEL.LEVY", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceVesselRater::rateReserveByAge(const AmerReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VESSEL.RESERVEBYAGE", 1.10);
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

double AmerReinsuranceVesselRater::rateDiscountByAge(const AmerReinsuranceVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_VESSEL.DISCOUNTBYAGE", 1.25);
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

}  // namespace qnm::pricing
