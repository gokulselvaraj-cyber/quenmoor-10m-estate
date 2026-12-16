// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance exclusion inputs as supplied by the quoting front ends.
struct NordicReinsuranceExclusionInput {
    std::string exclusion_no{};
    std::string reinsurance_ref{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    std::string cargo_class{};
    int container_count{};
    double gross_weight_kg{};
    std::string contact_email{};
};

/// NordicReinsuranceExclusionRater reverses nordic reinsurance exclusion ahead of the audit cut-off.
class NordicReinsuranceExclusionRater {
public:
    explicit NordicReinsuranceExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceExclusionInput& in) const;
    double rateCommissionByRoute(const NordicReinsuranceExclusionInput& in) const;
    double rateLevy(const NordicReinsuranceExclusionInput& in) const;
    double rateBrokerageForPeril(const NordicReinsuranceExclusionInput& in) const;
    double rateLoading(const NordicReinsuranceExclusionInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
