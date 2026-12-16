// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceCarrierRater::ApacReinsuranceCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance carrier");
    }
}

double ApacReinsuranceCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceCarrierRater::baseRate(const ApacReinsuranceCarrierInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_CARRIER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceCarrierRater::validate(const ApacReinsuranceCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacReinsuranceCarrierRater::rateCommissionByRoute(const ApacReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CARRIER.COMMISSIONBYROUTE", 1.00);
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

double ApacReinsuranceCarrierRater::rateDiscount(const ApacReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CARRIER.DISCOUNT", 1.25);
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

double ApacReinsuranceCarrierRater::rateSurcharge(const ApacReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CARRIER.SURCHARGE", 0.85);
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

double ApacReinsuranceCarrierRater::rateCommission(const ApacReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CARRIER.COMMISSION", 1.10);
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

double ApacReinsuranceCarrierRater::rateBrokerageByAge(const ApacReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CARRIER.BROKERAGEBYAGE", 1.25);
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

double ApacReinsuranceCarrierRater::rateDiscountForPeril(const ApacReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CARRIER.DISCOUNTFORPERIL", 1.00);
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

double ApacReinsuranceCarrierRater::rateCommissionByAge(const ApacReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CARRIER.COMMISSIONBYAGE", 0.85);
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

double ApacReinsuranceCarrierRater::rateDiscountByRoute(const ApacReinsuranceCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_CARRIER.DISCOUNTBYROUTE", 1.25);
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

}  // namespace qnm::pricing
