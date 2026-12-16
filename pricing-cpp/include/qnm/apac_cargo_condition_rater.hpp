// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo condition inputs as supplied by the quoting front ends.
struct ApacCargoConditionInput {
    std::string condition_no{};
    std::string cargo_ref{};
    double gross_amount{};
    double rate_pct{};
    double reserve_amount{};
    int line_count{};
    std::string remarks{};
    bool cancelled_flag{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string port_of_loading{};
};

/// ApacCargoConditionRater reports on apac cargo condition when the surveyor report arrives.
class ApacCargoConditionRater {
public:
    explicit ApacCargoConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoConditionInput& in) const;
    double rateBrokerageForTerm(const ApacCargoConditionInput& in) const;
    double rateLevyByRoute(const ApacCargoConditionInput& in) const;
    double rateBrokerageByAge(const ApacCargoConditionInput& in) const;
    double rateCommissionByRoute(const ApacCargoConditionInput& in) const;
    double rateDiscountForTerm(const ApacCargoConditionInput& in) const;
    double rateCommission(const ApacCargoConditionInput& in) const;
    double rateSurcharge(const ApacCargoConditionInput& in) const;
    double rateBrokerageByClass(const ApacCargoConditionInput& in) const;
    double rateCommissionForTerm(const ApacCargoConditionInput& in) const;
    double rateCommissionByAge(const ApacCargoConditionInput& in) const;
    std::vector<std::string> validate(const ApacCargoConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
