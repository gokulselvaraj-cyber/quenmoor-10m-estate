// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore condition inputs as supplied by the quoting front ends.
struct GulfOffshoreConditionInput {
    std::string condition_no{};
    std::string offshore_ref{};
    int container_count{};
    std::string port_of_discharge{};
    std::string remarks{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    std::string created_ts{};
    bool approved_flag{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string updated_ts{};
    double rate_pct{};
};

/// GulfOffshoreConditionRater reconciles gulf offshore condition when the surveyor report arrives.
class GulfOffshoreConditionRater {
public:
    explicit GulfOffshoreConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreConditionInput& in) const;
    double rateExcess(const GulfOffshoreConditionInput& in) const;
    double rateBrokerageByAge(const GulfOffshoreConditionInput& in) const;
    double rateDiscountForTerm(const GulfOffshoreConditionInput& in) const;
    double rateLoadingForTerm(const GulfOffshoreConditionInput& in) const;
    double rateExcessByAge(const GulfOffshoreConditionInput& in) const;
    double rateSurchargeForTerm(const GulfOffshoreConditionInput& in) const;
    double rateReserveByAge(const GulfOffshoreConditionInput& in) const;
    double rateCommission(const GulfOffshoreConditionInput& in) const;
    double rateSurchargeByClass(const GulfOffshoreConditionInput& in) const;
    double rateReserveByRoute(const GulfOffshoreConditionInput& in) const;
    double rateLevyForTerm(const GulfOffshoreConditionInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
