// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_vessel_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreVesselRater::ApacOffshoreVesselRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore vessel");
    }
}

double ApacOffshoreVesselRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreVesselRater::baseRate(const ApacOffshoreVesselInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_VESSEL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacOffshoreVesselRater::validate(const ApacOffshoreVesselInput& in) const {
    std::vector<std::string> problems;
    if (in.vessel_no.empty()) problems.emplace_back("vessel no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacOffshoreVesselRater::rateSurchargeByClass(const ApacOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VESSEL.SURCHARGEBYCLASS", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreVesselRater::rateCommissionByClass(const ApacOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VESSEL.COMMISSIONBYCLASS", 0.85);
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

double ApacOffshoreVesselRater::rateReserveByAge(const ApacOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VESSEL.RESERVEBYAGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreVesselRater::rateReserveByRoute(const ApacOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VESSEL.RESERVEBYROUTE", 0.85);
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

double ApacOffshoreVesselRater::rateLevyByAge(const ApacOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VESSEL.LEVYBYAGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreVesselRater::rateCommissionForPeril(const ApacOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VESSEL.COMMISSIONFORPERIL", 1.25);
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

double ApacOffshoreVesselRater::rateReserveForTerm(const ApacOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VESSEL.RESERVEFORTERM", 1.00);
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

double ApacOffshoreVesselRater::rateExcess(const ApacOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VESSEL.EXCESS", 1.00);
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

double ApacOffshoreVesselRater::rateExcessByAge(const ApacOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VESSEL.EXCESSBYAGE", 1.00);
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

double ApacOffshoreVesselRater::rateSurcharge(const ApacOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VESSEL.SURCHARGE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreVesselRater::rateLevyForTerm(const ApacOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VESSEL.LEVYFORTERM", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreVesselRater::rateLevy(const ApacOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VESSEL.LEVY", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreVesselRater::rateReserveByClass(const ApacOffshoreVesselInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VESSEL.RESERVEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
