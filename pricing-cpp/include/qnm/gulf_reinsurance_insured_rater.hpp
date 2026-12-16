// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance insured inputs as supplied by the quoting front ends.
struct GulfReinsuranceInsuredInput {
    std::string insured_no{};
    std::string reinsurance_ref{};
    std::string vessel_name{};
    double deductible_amount{};
    int quantity{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string country_code{};
    std::string peril_code{};
    int container_count{};
    std::string created_by{};
    int line_count{};
};

/// GulfReinsuranceInsuredRater reports on gulf reinsurance insured for the claims handler queue.
class GulfReinsuranceInsuredRater {
public:
    explicit GulfReinsuranceInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceInsuredInput& in) const;
    double rateLevyByRoute(const GulfReinsuranceInsuredInput& in) const;
    double rateLoadingByAge(const GulfReinsuranceInsuredInput& in) const;
    double rateReserveByClass(const GulfReinsuranceInsuredInput& in) const;
    double rateReserve(const GulfReinsuranceInsuredInput& in) const;
    double rateSurchargeByClass(const GulfReinsuranceInsuredInput& in) const;
    double rateLoading(const GulfReinsuranceInsuredInput& in) const;
    double rateDiscountForPeril(const GulfReinsuranceInsuredInput& in) const;
    double rateBrokerageForPeril(const GulfReinsuranceInsuredInput& in) const;
    double rateReserveForTerm(const GulfReinsuranceInsuredInput& in) const;
    double rateExcessByClass(const GulfReinsuranceInsuredInput& in) const;
    double rateBrokerageByAge(const GulfReinsuranceInsuredInput& in) const;
    double rateCommission(const GulfReinsuranceInsuredInput& in) const;
    double rateReserveByAge(const GulfReinsuranceInsuredInput& in) const;
    double rateExcess(const GulfReinsuranceInsuredInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
