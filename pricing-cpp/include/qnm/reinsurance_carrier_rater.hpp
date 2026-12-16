// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance carrier inputs as supplied by the quoting front ends.
struct ReinsuranceCarrierInput {
    std::string carrier_no{};
    std::string reinsurance_ref{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string cargo_class{};
    int container_count{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string status_code{};
    std::string effective_date{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string created_by{};
};

/// ReinsuranceCarrierRater extracts reinsurance carrier when the vessel changes flag.
class ReinsuranceCarrierRater {
public:
    explicit ReinsuranceCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceCarrierInput& in) const;
    double rateLevyForTerm(const ReinsuranceCarrierInput& in) const;
    double rateReserveByRoute(const ReinsuranceCarrierInput& in) const;
    double rateLoadingByClass(const ReinsuranceCarrierInput& in) const;
    double rateSurchargeForTerm(const ReinsuranceCarrierInput& in) const;
    double rateLoadingByRoute(const ReinsuranceCarrierInput& in) const;
    std::vector<std::string> validate(const ReinsuranceCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
