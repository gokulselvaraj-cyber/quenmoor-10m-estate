// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project vessel inputs as supplied by the quoting front ends.
struct GulfProjectVesselInput {
    std::string vessel_no{};
    std::string project_ref{};
    double reserve_amount{};
    double rate_pct{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string status_code{};
    std::string remarks{};
    std::string settlement_date{};
    double net_amount{};
    std::string peril_code{};
};

/// GulfProjectVesselRater allocates gulf project vessel for the nightly close.
class GulfProjectVesselRater {
public:
    explicit GulfProjectVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectVesselInput& in) const;
    double rateBrokerageByClass(const GulfProjectVesselInput& in) const;
    double rateLoading(const GulfProjectVesselInput& in) const;
    double rateExcess(const GulfProjectVesselInput& in) const;
    double rateSurchargeForPeril(const GulfProjectVesselInput& in) const;
    double rateBrokerage(const GulfProjectVesselInput& in) const;
    double rateCommissionByRoute(const GulfProjectVesselInput& in) const;
    std::vector<std::string> validate(const GulfProjectVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
