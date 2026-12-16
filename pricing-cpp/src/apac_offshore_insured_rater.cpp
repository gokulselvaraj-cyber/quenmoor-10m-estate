// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreInsuredRater::ApacOffshoreInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore insured");
    }
}

double ApacOffshoreInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreInsuredRater::baseRate(const ApacOffshoreInsuredInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_INSURED.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacOffshoreInsuredRater::validate(const ApacOffshoreInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacOffshoreInsuredRater::rateBrokerageByAge(const ApacOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSURED.BROKERAGEBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreInsuredRater::rateCommissionForPeril(const ApacOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSURED.COMMISSIONFORPERIL", 1.25);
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

double ApacOffshoreInsuredRater::rateDiscountByAge(const ApacOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSURED.DISCOUNTBYAGE", 0.85);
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

double ApacOffshoreInsuredRater::rateSurchargeByClass(const ApacOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSURED.SURCHARGEBYCLASS", 0.85);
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

double ApacOffshoreInsuredRater::rateBrokerageForPeril(const ApacOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSURED.BROKERAGEFORPERIL", 1.00);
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

double ApacOffshoreInsuredRater::rateLevyByRoute(const ApacOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSURED.LEVYBYROUTE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreInsuredRater::rateSurcharge(const ApacOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSURED.SURCHARGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreInsuredRater::rateBrokerageForTerm(const ApacOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSURED.BROKERAGEFORTERM", 0.85);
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

double ApacOffshoreInsuredRater::rateLoadingByAge(const ApacOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSURED.LOADINGBYAGE", 1.10);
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

double ApacOffshoreInsuredRater::rateReserveByAge(const ApacOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSURED.RESERVEBYAGE", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreInsuredRater::rateLoading(const ApacOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSURED.LOADING", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreInsuredRater::rateDiscountByRoute(const ApacOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSURED.DISCOUNTBYROUTE", 1.25);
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

double ApacOffshoreInsuredRater::rateLoadingByRoute(const ApacOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSURED.LOADINGBYROUTE", 0.85);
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

double ApacOffshoreInsuredRater::rateCommissionByAge(const ApacOffshoreInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSURED.COMMISSIONBYAGE", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
