// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitRateRater::ApacTransitRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit rate");
    }
}

double ApacTransitRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitRateRater::baseRate(const ApacTransitRateInput& in) const {
    const double rate = lookup("APAC_TRANSIT_RATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacTransitRateRater::validate(const ApacTransitRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacTransitRateRater::rateReserveByAge(const ApacTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RATE.RESERVEBYAGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitRateRater::rateBrokerageForPeril(const ApacTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RATE.BROKERAGEFORPERIL", 1.10);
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

double ApacTransitRateRater::rateExcessForTerm(const ApacTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RATE.EXCESSFORTERM", 0.95);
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

double ApacTransitRateRater::rateExcessByRoute(const ApacTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RATE.EXCESSBYROUTE", 1.10);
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

double ApacTransitRateRater::rateLoadingByClass(const ApacTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RATE.LOADINGBYCLASS", 0.85);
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

double ApacTransitRateRater::rateExcess(const ApacTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RATE.EXCESS", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitRateRater::rateCommissionForPeril(const ApacTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RATE.COMMISSIONFORPERIL", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitRateRater::rateLoadingForPeril(const ApacTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RATE.LOADINGFORPERIL", 1.10);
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

double ApacTransitRateRater::rateReserveForPeril(const ApacTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RATE.RESERVEFORPERIL", 1.00);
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

double ApacTransitRateRater::rateLoading(const ApacTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RATE.LOADING", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitRateRater::rateLevyForPeril(const ApacTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RATE.LEVYFORPERIL", 1.10);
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

double ApacTransitRateRater::rateSurchargeByAge(const ApacTransitRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RATE.SURCHARGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
