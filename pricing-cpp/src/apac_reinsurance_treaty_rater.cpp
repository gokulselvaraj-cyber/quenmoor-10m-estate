// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceTreatyRater::ApacReinsuranceTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance treaty");
    }
}

double ApacReinsuranceTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceTreatyRater::baseRate(const ApacReinsuranceTreatyInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceTreatyRater::validate(const ApacReinsuranceTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacReinsuranceTreatyRater::rateBrokerageByClass(const ApacReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TREATY.BROKERAGEBYCLASS", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceTreatyRater::rateReserveByAge(const ApacReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TREATY.RESERVEBYAGE", 0.95);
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

double ApacReinsuranceTreatyRater::rateLevyByRoute(const ApacReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TREATY.LEVYBYROUTE", 1.25);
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

double ApacReinsuranceTreatyRater::rateSurcharge(const ApacReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TREATY.SURCHARGE", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceTreatyRater::rateExcessForPeril(const ApacReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TREATY.EXCESSFORPERIL", 1.25);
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

double ApacReinsuranceTreatyRater::rateExcessByAge(const ApacReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TREATY.EXCESSBYAGE", 1.10);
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

double ApacReinsuranceTreatyRater::rateSurchargeByAge(const ApacReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TREATY.SURCHARGEBYAGE", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceTreatyRater::rateReserve(const ApacReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TREATY.RESERVE", 0.85);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceTreatyRater::rateDiscountForTerm(const ApacReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TREATY.DISCOUNTFORTERM", 1.10);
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

double ApacReinsuranceTreatyRater::rateCommissionForPeril(const ApacReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TREATY.COMMISSIONFORPERIL", 1.25);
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

double ApacReinsuranceTreatyRater::rateSurchargeByRoute(const ApacReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TREATY.SURCHARGEBYROUTE", 0.95);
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

double ApacReinsuranceTreatyRater::rateExcess(const ApacReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TREATY.EXCESS", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceTreatyRater::rateSurchargeByClass(const ApacReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_TREATY.SURCHARGEBYCLASS", 1.10);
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

}  // namespace qnm::pricing
