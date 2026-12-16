// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceTreatyRater::ReinsuranceTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance treaty");
    }
}

double ReinsuranceTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceTreatyRater::baseRate(const ReinsuranceTreatyInput& in) const {
    const double rate = lookup("REINSURANCE_TREATY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ReinsuranceTreatyRater::validate(const ReinsuranceTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double ReinsuranceTreatyRater::rateExcessForPeril(const ReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_TREATY.EXCESSFORPERIL", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceTreatyRater::rateLevyByClass(const ReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_TREATY.LEVYBYCLASS", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceTreatyRater::rateCommissionByRoute(const ReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_TREATY.COMMISSIONBYROUTE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceTreatyRater::rateExcessForTerm(const ReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_TREATY.EXCESSFORTERM", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceTreatyRater::rateLoadingForTerm(const ReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_TREATY.LOADINGFORTERM", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceTreatyRater::rateBrokerageByAge(const ReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_TREATY.BROKERAGEBYAGE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceTreatyRater::rateSurcharge(const ReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_TREATY.SURCHARGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceTreatyRater::rateLoadingByClass(const ReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_TREATY.LOADINGBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceTreatyRater::rateBrokerageForPeril(const ReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_TREATY.BROKERAGEFORPERIL", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceTreatyRater::rateReserveForPeril(const ReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_TREATY.RESERVEFORPERIL", 1.25);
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

double ReinsuranceTreatyRater::rateLevyByRoute(const ReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_TREATY.LEVYBYROUTE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceTreatyRater::rateBrokerage(const ReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_TREATY.BROKERAGE", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceTreatyRater::rateLevyByAge(const ReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_TREATY.LEVYBYAGE", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceTreatyRater::rateDiscountForPeril(const ReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_TREATY.DISCOUNTFORPERIL", 1.00);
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

}  // namespace qnm::pricing
