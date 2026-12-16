// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoRenewalRater::ApacCargoRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo renewal");
    }
}

double ApacCargoRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoRenewalRater::baseRate(const ApacCargoRenewalInput& in) const {
    const double rate = lookup("APAC_CARGO_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacCargoRenewalRater::validate(const ApacCargoRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double ApacCargoRenewalRater::rateLevyByAge(const ApacCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RENEWAL.LEVYBYAGE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRenewalRater::rateLoadingForTerm(const ApacCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RENEWAL.LOADINGFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRenewalRater::rateBrokerage(const ApacCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RENEWAL.BROKERAGE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRenewalRater::rateSurchargeByRoute(const ApacCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RENEWAL.SURCHARGEBYROUTE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRenewalRater::rateExcessByRoute(const ApacCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RENEWAL.EXCESSBYROUTE", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRenewalRater::rateCommissionForPeril(const ApacCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RENEWAL.COMMISSIONFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRenewalRater::rateReserveForPeril(const ApacCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RENEWAL.RESERVEFORPERIL", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRenewalRater::rateLevyForPeril(const ApacCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RENEWAL.LEVYFORPERIL", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRenewalRater::rateBrokerageByClass(const ApacCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RENEWAL.BROKERAGEBYCLASS", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRenewalRater::rateReserveForTerm(const ApacCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RENEWAL.RESERVEFORTERM", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRenewalRater::rateDiscountByClass(const ApacCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RENEWAL.DISCOUNTBYCLASS", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoRenewalRater::rateCommissionByAge(const ApacCargoRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_RENEWAL.COMMISSIONBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
