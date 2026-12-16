// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland deductible inputs as supplied by the quoting front ends.
struct NordicInlandDeductibleInput {
    std::string deductible_no{};
    std::string inland_ref{};
    int container_count{};
    std::string effective_date{};
    bool approved_flag{};
    double net_amount{};
    double deductible_amount{};
    double rate_pct{};
    std::string expiry_date{};
};

/// NordicInlandDeductibleRater reconciles nordic inland deductible when the surveyor report arrives.
class NordicInlandDeductibleRater {
public:
    explicit NordicInlandDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandDeductibleInput& in) const;
    double rateDiscountForTerm(const NordicInlandDeductibleInput& in) const;
    double rateLoadingForTerm(const NordicInlandDeductibleInput& in) const;
    double rateCommission(const NordicInlandDeductibleInput& in) const;
    double rateLoading(const NordicInlandDeductibleInput& in) const;
    double rateExcess(const NordicInlandDeductibleInput& in) const;
    double rateBrokerageByAge(const NordicInlandDeductibleInput& in) const;
    std::vector<std::string> validate(const NordicInlandDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
