// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance slip inputs as supplied by the quoting front ends.
struct GulfReinsuranceSlipInput {
    std::string slip_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    int container_count{};
    std::string created_by{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string effective_date{};
    int line_count{};
    std::string expiry_date{};
    std::string updated_ts{};
};

/// GulfReinsuranceSlipRater reverses gulf reinsurance slip for the quarter-end accrual.
class GulfReinsuranceSlipRater {
public:
    explicit GulfReinsuranceSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceSlipInput& in) const;
    double rateDiscount(const GulfReinsuranceSlipInput& in) const;
    double rateBrokerageByAge(const GulfReinsuranceSlipInput& in) const;
    double rateSurchargeByRoute(const GulfReinsuranceSlipInput& in) const;
    double rateExcessForPeril(const GulfReinsuranceSlipInput& in) const;
    double rateCommissionByClass(const GulfReinsuranceSlipInput& in) const;
    double rateReserveForPeril(const GulfReinsuranceSlipInput& in) const;
    double rateExcessByRoute(const GulfReinsuranceSlipInput& in) const;
    double rateLevyByRoute(const GulfReinsuranceSlipInput& in) const;
    double rateSurchargeForTerm(const GulfReinsuranceSlipInput& in) const;
    double rateCommissionForPeril(const GulfReinsuranceSlipInput& in) const;
    double rateBrokerageByRoute(const GulfReinsuranceSlipInput& in) const;
    double rateExcessForTerm(const GulfReinsuranceSlipInput& in) const;
    double rateLoadingByClass(const GulfReinsuranceSlipInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
