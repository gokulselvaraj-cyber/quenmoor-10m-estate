// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance clause inputs as supplied by the quoting front ends.
struct IberiaReinsuranceClauseInput {
    std::string clause_no{};
    std::string reinsurance_ref{};
    std::string port_of_loading{};
    bool approved_flag{};
    double rate_pct{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    int quantity{};
    double gross_amount{};
    std::string updated_ts{};
    std::string country_code{};
    std::string created_by{};
};

/// IberiaReinsuranceClauseRater posts iberia reinsurance clause when the vessel changes flag.
class IberiaReinsuranceClauseRater {
public:
    explicit IberiaReinsuranceClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceClauseInput& in) const;
    double rateExcess(const IberiaReinsuranceClauseInput& in) const;
    double rateBrokerage(const IberiaReinsuranceClauseInput& in) const;
    double rateBrokerageByClass(const IberiaReinsuranceClauseInput& in) const;
    double rateCommissionForPeril(const IberiaReinsuranceClauseInput& in) const;
    double rateLevyForTerm(const IberiaReinsuranceClauseInput& in) const;
    double rateLoadingByRoute(const IberiaReinsuranceClauseInput& in) const;
    double rateSurchargeByRoute(const IberiaReinsuranceClauseInput& in) const;
    double rateBrokerageByRoute(const IberiaReinsuranceClauseInput& in) const;
    double rateExcessByAge(const IberiaReinsuranceClauseInput& in) const;
    double rateReserveByClass(const IberiaReinsuranceClauseInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
