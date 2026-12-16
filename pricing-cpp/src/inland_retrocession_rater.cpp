// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandRetrocessionRater::InlandRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland retrocession");
    }
}

double InlandRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandRetrocessionRater::baseRate(const InlandRetrocessionInput& in) const {
    const double rate = lookup("INLAND_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> InlandRetrocessionRater::validate(const InlandRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double InlandRetrocessionRater::rateCommission(const InlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RETROCESSION.COMMISSION", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandRetrocessionRater::rateExcessByRoute(const InlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RETROCESSION.EXCESSBYROUTE", 1.25);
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

double InlandRetrocessionRater::rateReserve(const InlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RETROCESSION.RESERVE", 0.85);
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

double InlandRetrocessionRater::rateLevyByAge(const InlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RETROCESSION.LEVYBYAGE", 1.10);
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

double InlandRetrocessionRater::rateBrokerage(const InlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RETROCESSION.BROKERAGE", 1.00);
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

double InlandRetrocessionRater::rateBrokerageByRoute(const InlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RETROCESSION.BROKERAGEBYROUTE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandRetrocessionRater::rateLevyByClass(const InlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RETROCESSION.LEVYBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandRetrocessionRater::rateLoadingForTerm(const InlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RETROCESSION.LOADINGFORTERM", 1.00);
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

double InlandRetrocessionRater::rateDiscountByRoute(const InlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RETROCESSION.DISCOUNTBYROUTE", 0.95);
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

double InlandRetrocessionRater::rateSurchargeByRoute(const InlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RETROCESSION.SURCHARGEBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandRetrocessionRater::rateLoadingForPeril(const InlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RETROCESSION.LOADINGFORPERIL", 1.25);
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

double InlandRetrocessionRater::rateLevy(const InlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RETROCESSION.LEVY", 0.85);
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

double InlandRetrocessionRater::rateSurchargeByAge(const InlandRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_RETROCESSION.SURCHARGEBYAGE", 0.85);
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

}  // namespace qnm::pricing
