// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance depot inputs as supplied by the quoting front ends.
struct ReinsuranceDepotInput {
    std::string depot_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    std::string peril_code{};
    double net_amount{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string effective_date{};
    bool cancelled_flag{};
    int quantity{};
    std::string remarks{};
};

/// ReinsuranceDepotRater flags reinsurance depot for the nightly close.
class ReinsuranceDepotRater {
public:
    explicit ReinsuranceDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceDepotInput& in) const;
    double rateCommissionForPeril(const ReinsuranceDepotInput& in) const;
    double rateReserveForPeril(const ReinsuranceDepotInput& in) const;
    double rateExcessByAge(const ReinsuranceDepotInput& in) const;
    double rateLoadingForTerm(const ReinsuranceDepotInput& in) const;
    double rateCommissionByRoute(const ReinsuranceDepotInput& in) const;
    double rateDiscount(const ReinsuranceDepotInput& in) const;
    double rateBrokerageForPeril(const ReinsuranceDepotInput& in) const;
    std::vector<std::string> validate(const ReinsuranceDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
