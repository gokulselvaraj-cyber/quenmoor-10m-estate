// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance settlement inputs as supplied by the quoting front ends.
struct GulfReinsuranceSettlementInput {
    std::string settlement_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    double rate_pct{};
    std::string currency_code{};
    std::string broker_ref{};
    std::string created_by{};
    std::string status_code{};
    std::string updated_ts{};
    std::string voyage_ref{};
};

/// GulfReinsuranceSettlementRater screens gulf reinsurance settlement after the broker amends the slip.
class GulfReinsuranceSettlementRater {
public:
    explicit GulfReinsuranceSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceSettlementInput& in) const;
    double rateLevyByRoute(const GulfReinsuranceSettlementInput& in) const;
    double rateCommission(const GulfReinsuranceSettlementInput& in) const;
    double rateExcessByClass(const GulfReinsuranceSettlementInput& in) const;
    double rateExcess(const GulfReinsuranceSettlementInput& in) const;
    double rateLoadingForTerm(const GulfReinsuranceSettlementInput& in) const;
    double rateLoading(const GulfReinsuranceSettlementInput& in) const;
    double rateReserveByRoute(const GulfReinsuranceSettlementInput& in) const;
    double rateLevyByClass(const GulfReinsuranceSettlementInput& in) const;
    double rateSurchargeForPeril(const GulfReinsuranceSettlementInput& in) const;
    double rateBrokerage(const GulfReinsuranceSettlementInput& in) const;
    double rateReserveByAge(const GulfReinsuranceSettlementInput& in) const;
    double rateSurchargeForTerm(const GulfReinsuranceSettlementInput& in) const;
    double rateReserveByClass(const GulfReinsuranceSettlementInput& in) const;
    double rateLevy(const GulfReinsuranceSettlementInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
