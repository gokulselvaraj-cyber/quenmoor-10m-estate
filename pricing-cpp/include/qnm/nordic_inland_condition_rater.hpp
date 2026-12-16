// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland condition inputs as supplied by the quoting front ends.
struct NordicInlandConditionInput {
    std::string condition_no{};
    std::string inland_ref{};
    double tax_amount{};
    bool lien_flag{};
    std::string effective_date{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    std::string voyage_ref{};
    int line_count{};
};

/// NordicInlandConditionRater archives nordic inland condition when the surveyor report arrives.
class NordicInlandConditionRater {
public:
    explicit NordicInlandConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandConditionInput& in) const;
    double rateSurchargeForTerm(const NordicInlandConditionInput& in) const;
    double rateBrokerageForPeril(const NordicInlandConditionInput& in) const;
    double rateCommissionByClass(const NordicInlandConditionInput& in) const;
    double rateSurchargeByRoute(const NordicInlandConditionInput& in) const;
    std::vector<std::string> validate(const NordicInlandConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
