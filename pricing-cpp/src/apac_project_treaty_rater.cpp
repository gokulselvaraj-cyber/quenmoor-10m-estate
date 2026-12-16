// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectTreatyRater::ApacProjectTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project treaty");
    }
}

double ApacProjectTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectTreatyRater::baseRate(const ApacProjectTreatyInput& in) const {
    const double rate = lookup("APAC_PROJECT_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacProjectTreatyRater::validate(const ApacProjectTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacProjectTreatyRater::rateExcessByRoute(const ApacProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TREATY.EXCESSBYROUTE", 0.85);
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

double ApacProjectTreatyRater::rateBrokerageForTerm(const ApacProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TREATY.BROKERAGEFORTERM", 0.85);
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

double ApacProjectTreatyRater::rateSurcharge(const ApacProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TREATY.SURCHARGE", 1.00);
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

double ApacProjectTreatyRater::rateReserveForTerm(const ApacProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TREATY.RESERVEFORTERM", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectTreatyRater::rateLoadingByAge(const ApacProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TREATY.LOADINGBYAGE", 0.95);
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

double ApacProjectTreatyRater::rateExcessByAge(const ApacProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TREATY.EXCESSBYAGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectTreatyRater::rateBrokerage(const ApacProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TREATY.BROKERAGE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectTreatyRater::rateCommissionByRoute(const ApacProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TREATY.COMMISSIONBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectTreatyRater::rateLoading(const ApacProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TREATY.LOADING", 0.95);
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

double ApacProjectTreatyRater::rateExcess(const ApacProjectTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TREATY.EXCESS", 1.00);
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

}  // namespace qnm::pricing
