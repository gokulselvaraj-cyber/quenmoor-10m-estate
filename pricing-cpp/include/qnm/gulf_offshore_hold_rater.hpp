// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore hold inputs as supplied by the quoting front ends.
struct GulfOffshoreHoldInput {
    std::string hold_no{};
    std::string offshore_ref{};
    int quantity{};
    double sum_insured{};
    std::string currency_code{};
    std::string country_code{};
    std::string broker_ref{};
    int priority{};
    double rate_pct{};
    double deductible_amount{};
};

/// GulfOffshoreHoldRater flags gulf offshore hold for the monthly bordereau.
class GulfOffshoreHoldRater {
public:
    explicit GulfOffshoreHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreHoldInput& in) const;
    double rateBrokerageForTerm(const GulfOffshoreHoldInput& in) const;
    double rateReserveByClass(const GulfOffshoreHoldInput& in) const;
    double rateCommissionByClass(const GulfOffshoreHoldInput& in) const;
    double rateDiscountByRoute(const GulfOffshoreHoldInput& in) const;
    double rateLevyByClass(const GulfOffshoreHoldInput& in) const;
    double rateLevyForTerm(const GulfOffshoreHoldInput& in) const;
    double rateExcess(const GulfOffshoreHoldInput& in) const;
    double rateSurchargeForPeril(const GulfOffshoreHoldInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
