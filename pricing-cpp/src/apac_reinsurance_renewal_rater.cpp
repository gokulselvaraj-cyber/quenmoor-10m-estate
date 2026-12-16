// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceRenewalRater::ApacReinsuranceRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance renewal");
    }
}

double ApacReinsuranceRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceRenewalRater::baseRate(const ApacReinsuranceRenewalInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacReinsuranceRenewalRater::validate(const ApacReinsuranceRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacReinsuranceRenewalRater::rateCommissionByAge(const ApacReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RENEWAL.COMMISSIONBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRenewalRater::rateCommissionByClass(const ApacReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RENEWAL.COMMISSIONBYCLASS", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRenewalRater::rateDiscountForPeril(const ApacReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RENEWAL.DISCOUNTFORPERIL", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRenewalRater::rateReserveByRoute(const ApacReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RENEWAL.RESERVEBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRenewalRater::rateSurchargeByAge(const ApacReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RENEWAL.SURCHARGEBYAGE", 1.00);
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

double ApacReinsuranceRenewalRater::rateReserveByAge(const ApacReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RENEWAL.RESERVEBYAGE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRenewalRater::rateLevyForTerm(const ApacReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RENEWAL.LEVYFORTERM", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRenewalRater::rateSurchargeForTerm(const ApacReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RENEWAL.SURCHARGEFORTERM", 1.00);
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

double ApacReinsuranceRenewalRater::rateExcessByRoute(const ApacReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RENEWAL.EXCESSBYROUTE", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRenewalRater::rateLevyByAge(const ApacReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RENEWAL.LEVYBYAGE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRenewalRater::rateReserveForPeril(const ApacReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RENEWAL.RESERVEFORPERIL", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceRenewalRater::rateLoadingByRoute(const ApacReinsuranceRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_RENEWAL.LOADINGBYROUTE", 0.95);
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

}  // namespace qnm::pricing
