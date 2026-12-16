// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceTreatyRater::GulfReinsuranceTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance treaty");
    }
}

double GulfReinsuranceTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceTreatyRater::baseRate(const GulfReinsuranceTreatyInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> GulfReinsuranceTreatyRater::validate(const GulfReinsuranceTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double GulfReinsuranceTreatyRater::rateLoadingByRoute(const GulfReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_TREATY.LOADINGBYROUTE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceTreatyRater::rateReserveByAge(const GulfReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_TREATY.RESERVEBYAGE", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceTreatyRater::rateDiscountByClass(const GulfReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_TREATY.DISCOUNTBYCLASS", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceTreatyRater::rateReserve(const GulfReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_TREATY.RESERVE", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceTreatyRater::rateDiscountByAge(const GulfReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_TREATY.DISCOUNTBYAGE", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceTreatyRater::rateLevy(const GulfReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_TREATY.LEVY", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceTreatyRater::rateCommissionByClass(const GulfReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_TREATY.COMMISSIONBYCLASS", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceTreatyRater::rateSurcharge(const GulfReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_TREATY.SURCHARGE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceTreatyRater::rateBrokerageByAge(const GulfReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_TREATY.BROKERAGEBYAGE", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceTreatyRater::rateReserveForTerm(const GulfReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_TREATY.RESERVEFORTERM", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceTreatyRater::rateLevyByClass(const GulfReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_TREATY.LEVYBYCLASS", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceTreatyRater::rateDiscount(const GulfReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_TREATY.DISCOUNT", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
