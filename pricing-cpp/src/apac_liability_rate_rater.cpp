// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityRateRater::ApacLiabilityRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability rate");
    }
}

double ApacLiabilityRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityRateRater::baseRate(const ApacLiabilityRateInput& in) const {
    const double rate = lookup("APAC_LIABILITY_RATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacLiabilityRateRater::validate(const ApacLiabilityRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacLiabilityRateRater::rateBrokerageForPeril(const ApacLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RATE.BROKERAGEFORPERIL", 1.00);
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

double ApacLiabilityRateRater::rateSurchargeByClass(const ApacLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RATE.SURCHARGEBYCLASS", 1.10);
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

double ApacLiabilityRateRater::rateBrokerage(const ApacLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RATE.BROKERAGE", 1.25);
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

double ApacLiabilityRateRater::rateExcessByRoute(const ApacLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RATE.EXCESSBYROUTE", 1.10);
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

double ApacLiabilityRateRater::rateBrokerageByClass(const ApacLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RATE.BROKERAGEBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRateRater::rateExcessByAge(const ApacLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RATE.EXCESSBYAGE", 0.85);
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

double ApacLiabilityRateRater::rateLevy(const ApacLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RATE.LEVY", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRateRater::rateExcessByClass(const ApacLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RATE.EXCESSBYCLASS", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRateRater::rateBrokerageForTerm(const ApacLiabilityRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_RATE.BROKERAGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
