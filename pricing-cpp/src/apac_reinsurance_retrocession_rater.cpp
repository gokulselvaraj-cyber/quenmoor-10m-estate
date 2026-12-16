// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceRetrocessionRater::ApacReinsuranceRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance retrocession");
    }
}

double ApacReinsuranceRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceRetrocessionRater::baseRate(const ApacReinsuranceRetrocessionInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacReinsuranceRetrocessionRater::validate(const ApacReinsuranceRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ApacReinsuranceRetrocessionRater::rateSurchargeByClass(const ApacReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RETROCESSION.SURCHARGEBYCLASS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRetrocessionRater::rateSurchargeForTerm(const ApacReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RETROCESSION.SURCHARGEFORTERM", 1.25);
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

double ApacReinsuranceRetrocessionRater::rateBrokerageForTerm(const ApacReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RETROCESSION.BROKERAGEFORTERM", 0.95);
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

double ApacReinsuranceRetrocessionRater::rateLoadingByClass(const ApacReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RETROCESSION.LOADINGBYCLASS", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRetrocessionRater::rateBrokerageForPeril(const ApacReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RETROCESSION.BROKERAGEFORPERIL", 0.85);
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

double ApacReinsuranceRetrocessionRater::rateLoadingByAge(const ApacReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RETROCESSION.LOADINGBYAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRetrocessionRater::rateSurchargeByRoute(const ApacReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RETROCESSION.SURCHARGEBYROUTE", 1.25);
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

double ApacReinsuranceRetrocessionRater::rateLevyForTerm(const ApacReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RETROCESSION.LEVYFORTERM", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRetrocessionRater::rateCommissionByAge(const ApacReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RETROCESSION.COMMISSIONBYAGE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRetrocessionRater::rateExcessByRoute(const ApacReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RETROCESSION.EXCESSBYROUTE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRetrocessionRater::rateExcessByAge(const ApacReinsuranceRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RETROCESSION.EXCESSBYAGE", 1.10);
    if (in.reserve_amount > 1000) {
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
