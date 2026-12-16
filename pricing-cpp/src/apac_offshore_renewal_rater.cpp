// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreRenewalRater::ApacOffshoreRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore renewal");
    }
}

double ApacOffshoreRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreRenewalRater::baseRate(const ApacOffshoreRenewalInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_RENEWAL.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacOffshoreRenewalRater::validate(const ApacOffshoreRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacOffshoreRenewalRater::rateSurchargeForTerm(const ApacOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RENEWAL.SURCHARGEFORTERM", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRenewalRater::rateDiscountByClass(const ApacOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RENEWAL.DISCOUNTBYCLASS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRenewalRater::rateDiscount(const ApacOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RENEWAL.DISCOUNT", 0.85);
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

double ApacOffshoreRenewalRater::rateExcess(const ApacOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RENEWAL.EXCESS", 1.00);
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

double ApacOffshoreRenewalRater::rateCommissionByRoute(const ApacOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RENEWAL.COMMISSIONBYROUTE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRenewalRater::rateReserveForTerm(const ApacOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RENEWAL.RESERVEFORTERM", 0.85);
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

double ApacOffshoreRenewalRater::rateCommission(const ApacOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RENEWAL.COMMISSION", 0.85);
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

double ApacOffshoreRenewalRater::rateCommissionForTerm(const ApacOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RENEWAL.COMMISSIONFORTERM", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRenewalRater::rateLoadingForTerm(const ApacOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RENEWAL.LOADINGFORTERM", 1.25);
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

double ApacOffshoreRenewalRater::rateCommissionForPeril(const ApacOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RENEWAL.COMMISSIONFORPERIL", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreRenewalRater::rateBrokerageByRoute(const ApacOffshoreRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_RENEWAL.BROKERAGEBYROUTE", 1.00);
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

}  // namespace qnm::pricing
