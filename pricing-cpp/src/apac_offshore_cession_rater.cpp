// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreCessionRater::ApacOffshoreCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore cession");
    }
}

double ApacOffshoreCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreCessionRater::baseRate(const ApacOffshoreCessionInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_CESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacOffshoreCessionRater::validate(const ApacOffshoreCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacOffshoreCessionRater::rateSurcharge(const ApacOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CESSION.SURCHARGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCessionRater::rateExcessForTerm(const ApacOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CESSION.EXCESSFORTERM", 1.25);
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

double ApacOffshoreCessionRater::rateLevyByClass(const ApacOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CESSION.LEVYBYCLASS", 1.10);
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

double ApacOffshoreCessionRater::rateSurchargeByAge(const ApacOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CESSION.SURCHARGEBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCessionRater::rateLoadingByClass(const ApacOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CESSION.LOADINGBYCLASS", 0.95);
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

double ApacOffshoreCessionRater::rateBrokerageByAge(const ApacOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CESSION.BROKERAGEBYAGE", 0.95);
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

double ApacOffshoreCessionRater::rateBrokerageByClass(const ApacOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CESSION.BROKERAGEBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCessionRater::rateLoadingByAge(const ApacOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CESSION.LOADINGBYAGE", 0.95);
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

double ApacOffshoreCessionRater::rateBrokerage(const ApacOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CESSION.BROKERAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCessionRater::rateCommissionByRoute(const ApacOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CESSION.COMMISSIONBYROUTE", 0.95);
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

double ApacOffshoreCessionRater::rateSurchargeByRoute(const ApacOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CESSION.SURCHARGEBYROUTE", 1.10);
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

double ApacOffshoreCessionRater::rateReserveForPeril(const ApacOffshoreCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CESSION.RESERVEFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
