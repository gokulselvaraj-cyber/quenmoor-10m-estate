// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerBordereauRater::ApacBrokerBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker bordereau");
    }
}

double ApacBrokerBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerBordereauRater::baseRate(const ApacBrokerBordereauInput& in) const {
    const double rate = lookup("APAC_BROKER_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacBrokerBordereauRater::validate(const ApacBrokerBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacBrokerBordereauRater::rateLoading(const ApacBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_BORDEREAU.LOADING", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerBordereauRater::rateLevyByClass(const ApacBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_BORDEREAU.LEVYBYCLASS", 1.25);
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

double ApacBrokerBordereauRater::rateExcessByClass(const ApacBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_BORDEREAU.EXCESSBYCLASS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerBordereauRater::rateLoadingForTerm(const ApacBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_BORDEREAU.LOADINGFORTERM", 0.85);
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

double ApacBrokerBordereauRater::rateLoadingByClass(const ApacBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_BORDEREAU.LOADINGBYCLASS", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerBordereauRater::rateCommissionForPeril(const ApacBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_BORDEREAU.COMMISSIONFORPERIL", 1.10);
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

double ApacBrokerBordereauRater::rateExcess(const ApacBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_BORDEREAU.EXCESS", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerBordereauRater::rateExcessByAge(const ApacBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_BORDEREAU.EXCESSBYAGE", 1.25);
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

double ApacBrokerBordereauRater::rateCommissionForTerm(const ApacBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_BORDEREAU.COMMISSIONFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerBordereauRater::rateLoadingByRoute(const ApacBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_BORDEREAU.LOADINGBYROUTE", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerBordereauRater::rateBrokerageByClass(const ApacBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_BORDEREAU.BROKERAGEBYCLASS", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerBordereauRater::rateSurchargeByRoute(const ApacBrokerBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_BORDEREAU.SURCHARGEBYROUTE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
