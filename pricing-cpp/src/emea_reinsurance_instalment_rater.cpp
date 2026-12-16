// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceInstalmentRater::EmeaReinsuranceInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance instalment");
    }
}

double EmeaReinsuranceInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceInstalmentRater::baseRate(const EmeaReinsuranceInstalmentInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceInstalmentRater::validate(const EmeaReinsuranceInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaReinsuranceInstalmentRater::rateBrokerageByRoute(const EmeaReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSTALMENT.BROKERAGEBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceInstalmentRater::rateBrokerageForPeril(const EmeaReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSTALMENT.BROKERAGEFORPERIL", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceInstalmentRater::rateLoading(const EmeaReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSTALMENT.LOADING", 1.10);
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

double EmeaReinsuranceInstalmentRater::rateSurchargeForTerm(const EmeaReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSTALMENT.SURCHARGEFORTERM", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceInstalmentRater::rateBrokerage(const EmeaReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSTALMENT.BROKERAGE", 1.10);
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

double EmeaReinsuranceInstalmentRater::rateReserveForPeril(const EmeaReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSTALMENT.RESERVEFORPERIL", 1.00);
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

double EmeaReinsuranceInstalmentRater::rateReserveByRoute(const EmeaReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSTALMENT.RESERVEBYROUTE", 1.25);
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

double EmeaReinsuranceInstalmentRater::rateLoadingByAge(const EmeaReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSTALMENT.LOADINGBYAGE", 1.10);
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

double EmeaReinsuranceInstalmentRater::rateLoadingByRoute(const EmeaReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSTALMENT.LOADINGBYROUTE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceInstalmentRater::rateExcessByAge(const EmeaReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSTALMENT.EXCESSBYAGE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceInstalmentRater::rateReserve(const EmeaReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSTALMENT.RESERVE", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceInstalmentRater::rateSurchargeForPeril(const EmeaReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSTALMENT.SURCHARGEFORPERIL", 0.95);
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

double EmeaReinsuranceInstalmentRater::rateExcessByClass(const EmeaReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_INSTALMENT.EXCESSBYCLASS", 0.95);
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

}  // namespace qnm::pricing
