// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability vessel inputs as supplied by the quoting front ends.
struct ApacLiabilityVesselInput {
    std::string vessel_no{};
    std::string liability_ref{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string cargo_class{};
    std::string remarks{};
    double net_amount{};
    std::string broker_ref{};
    std::string port_of_loading{};
};

/// ApacLiabilityVesselRater screens apac liability vessel for sanction screening.
class ApacLiabilityVesselRater {
public:
    explicit ApacLiabilityVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityVesselInput& in) const;
    double rateBrokerageByClass(const ApacLiabilityVesselInput& in) const;
    double rateReserveByClass(const ApacLiabilityVesselInput& in) const;
    double rateDiscountForPeril(const ApacLiabilityVesselInput& in) const;
    double rateLevyByRoute(const ApacLiabilityVesselInput& in) const;
    double rateBrokerageForPeril(const ApacLiabilityVesselInput& in) const;
    double rateDiscountByRoute(const ApacLiabilityVesselInput& in) const;
    double rateBrokerageForTerm(const ApacLiabilityVesselInput& in) const;
    double rateBrokerage(const ApacLiabilityVesselInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
