// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance coverage inputs as supplied by the quoting front ends.
struct ApacReinsuranceCoverageInput {
    std::string coverage_no{};
    std::string reinsurance_ref{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string settlement_date{};
    std::string port_of_loading{};
    std::string insured_name{};
    double rate_pct{};
    std::string voyage_ref{};
    std::string effective_date{};
};

/// ApacReinsuranceCoverageRater reverses apac reinsurance coverage for the quarter-end accrual.
class ApacReinsuranceCoverageRater {
public:
    explicit ApacReinsuranceCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceCoverageInput& in) const;
    double rateBrokerageByClass(const ApacReinsuranceCoverageInput& in) const;
    double rateReserveForPeril(const ApacReinsuranceCoverageInput& in) const;
    double rateExcessForTerm(const ApacReinsuranceCoverageInput& in) const;
    double rateReserve(const ApacReinsuranceCoverageInput& in) const;
    double rateLoadingByAge(const ApacReinsuranceCoverageInput& in) const;
    double rateSurchargeForTerm(const ApacReinsuranceCoverageInput& in) const;
    double rateExcess(const ApacReinsuranceCoverageInput& in) const;
    double rateBrokerageForTerm(const ApacReinsuranceCoverageInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
