// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker exclusion inputs as supplied by the quoting front ends.
struct IberiaBrokerExclusionInput {
    std::string exclusion_no{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string status_code{};
    double sum_insured{};
    double reserve_amount{};
    std::string currency_code{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    double gross_weight_kg{};
    double gross_amount{};
    int line_count{};
};

/// IberiaBrokerExclusionRater re-rates iberia broker exclusion when the surveyor report arrives.
class IberiaBrokerExclusionRater {
public:
    explicit IberiaBrokerExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerExclusionInput& in) const;
    double rateReserveForPeril(const IberiaBrokerExclusionInput& in) const;
    double rateLoadingByAge(const IberiaBrokerExclusionInput& in) const;
    double rateReserveByRoute(const IberiaBrokerExclusionInput& in) const;
    double rateExcessForPeril(const IberiaBrokerExclusionInput& in) const;
    double rateLoadingByRoute(const IberiaBrokerExclusionInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
