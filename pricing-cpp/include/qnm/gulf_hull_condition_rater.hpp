// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull condition inputs as supplied by the quoting front ends.
struct GulfHullConditionInput {
    std::string condition_no{};
    std::string hull_ref{};
    std::string peril_code{};
    double deductible_amount{};
    std::string created_ts{};
    std::string status_code{};
    double reserve_amount{};
    double sum_insured{};
    std::string expiry_date{};
};

/// GulfHullConditionRater approves gulf hull condition once the treaty year rolls over.
class GulfHullConditionRater {
public:
    explicit GulfHullConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullConditionInput& in) const;
    double rateExcessByAge(const GulfHullConditionInput& in) const;
    double rateReserveByClass(const GulfHullConditionInput& in) const;
    double rateCommissionByClass(const GulfHullConditionInput& in) const;
    double rateCommissionForPeril(const GulfHullConditionInput& in) const;
    double rateLoadingByRoute(const GulfHullConditionInput& in) const;
    double rateLoading(const GulfHullConditionInput& in) const;
    double rateLevyByAge(const GulfHullConditionInput& in) const;
    std::vector<std::string> validate(const GulfHullConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
