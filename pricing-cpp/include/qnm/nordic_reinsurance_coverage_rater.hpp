// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance coverage inputs as supplied by the quoting front ends.
struct NordicReinsuranceCoverageInput {
    std::string coverage_no{};
    std::string reinsurance_ref{};
    std::string created_by{};
    std::string port_of_discharge{};
    int line_count{};
    std::string currency_code{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    std::string broker_ref{};
    std::string remarks{};
    std::string status_code{};
    std::string updated_ts{};
    std::string effective_date{};
    bool cancelled_flag{};
};

/// NordicReinsuranceCoverageRater reports on nordic reinsurance coverage when the surveyor report arrives.
class NordicReinsuranceCoverageRater {
public:
    explicit NordicReinsuranceCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceCoverageInput& in) const;
    double rateExcessForPeril(const NordicReinsuranceCoverageInput& in) const;
    double rateExcessByAge(const NordicReinsuranceCoverageInput& in) const;
    double rateBrokerageForPeril(const NordicReinsuranceCoverageInput& in) const;
    double rateLevyForTerm(const NordicReinsuranceCoverageInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceCoverageInput& in) const;
    double rateReserveForTerm(const NordicReinsuranceCoverageInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
