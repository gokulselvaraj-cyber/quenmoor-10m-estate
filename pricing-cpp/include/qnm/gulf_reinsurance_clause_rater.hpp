// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance clause inputs as supplied by the quoting front ends.
struct GulfReinsuranceClauseInput {
    std::string clause_no{};
    std::string reinsurance_ref{};
    std::string created_by{};
    std::string port_of_discharge{};
    int quantity{};
    std::string peril_code{};
    int line_count{};
    double tax_amount{};
    std::string remarks{};
};

/// GulfReinsuranceClauseRater loads gulf reinsurance clause when the surveyor report arrives.
class GulfReinsuranceClauseRater {
public:
    explicit GulfReinsuranceClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceClauseInput& in) const;
    double rateSurchargeByAge(const GulfReinsuranceClauseInput& in) const;
    double rateReserveByAge(const GulfReinsuranceClauseInput& in) const;
    double rateDiscountByRoute(const GulfReinsuranceClauseInput& in) const;
    double rateLevy(const GulfReinsuranceClauseInput& in) const;
    double rateExcess(const GulfReinsuranceClauseInput& in) const;
    double rateReserveByClass(const GulfReinsuranceClauseInput& in) const;
    double rateCommission(const GulfReinsuranceClauseInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
