// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore condition inputs as supplied by the quoting front ends.
struct AmerOffshoreConditionInput {
    std::string condition_no{};
    std::string offshore_ref{};
    std::string remarks{};
    std::string effective_date{};
    int line_count{};
    std::string peril_code{};
    int quantity{};
    std::string contact_email{};
    double rate_pct{};
    double gross_amount{};
    std::string broker_ref{};
    std::string country_code{};
    int container_count{};
    double reserve_amount{};
};

/// AmerOffshoreConditionRater screens amer offshore condition before it reaches the ledger.
class AmerOffshoreConditionRater {
public:
    explicit AmerOffshoreConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreConditionInput& in) const;
    double rateReserveByRoute(const AmerOffshoreConditionInput& in) const;
    double rateLevyByAge(const AmerOffshoreConditionInput& in) const;
    double rateCommissionForPeril(const AmerOffshoreConditionInput& in) const;
    double rateReserve(const AmerOffshoreConditionInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
