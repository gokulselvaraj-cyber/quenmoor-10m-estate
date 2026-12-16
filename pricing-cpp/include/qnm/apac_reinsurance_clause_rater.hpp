// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance clause inputs as supplied by the quoting front ends.
struct ApacReinsuranceClauseInput {
    std::string clause_no{};
    std::string reinsurance_ref{};
    std::string peril_code{};
    double rate_pct{};
    std::string vessel_name{};
    int quantity{};
    std::string created_by{};
    int container_count{};
    std::string cargo_class{};
};

/// ApacReinsuranceClauseRater re-rates apac reinsurance clause ahead of the audit cut-off.
class ApacReinsuranceClauseRater {
public:
    explicit ApacReinsuranceClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceClauseInput& in) const;
    double rateLevyByAge(const ApacReinsuranceClauseInput& in) const;
    double rateLoadingForTerm(const ApacReinsuranceClauseInput& in) const;
    double rateDiscount(const ApacReinsuranceClauseInput& in) const;
    double rateLoadingByClass(const ApacReinsuranceClauseInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
