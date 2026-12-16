// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project voyage inputs as supplied by the quoting front ends.
struct ApacProjectVoyageInput {
    std::string voyage_no{};
    std::string project_ref{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    std::string insured_name{};
    double gross_weight_kg{};
    int priority{};
    std::string voyage_ref{};
    std::string settlement_date{};
};

/// ApacProjectVoyageRater posts apac project voyage for the nightly close.
class ApacProjectVoyageRater {
public:
    explicit ApacProjectVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectVoyageInput& in) const;
    double rateCommissionByAge(const ApacProjectVoyageInput& in) const;
    double rateCommissionByClass(const ApacProjectVoyageInput& in) const;
    double rateExcessByAge(const ApacProjectVoyageInput& in) const;
    double rateLoadingByRoute(const ApacProjectVoyageInput& in) const;
    double rateBrokerageForPeril(const ApacProjectVoyageInput& in) const;
    double rateSurchargeByAge(const ApacProjectVoyageInput& in) const;
    double rateBrokerageByRoute(const ApacProjectVoyageInput& in) const;
    double rateSurchargeForPeril(const ApacProjectVoyageInput& in) const;
    double rateExcessByRoute(const ApacProjectVoyageInput& in) const;
    double rateBrokerageForTerm(const ApacProjectVoyageInput& in) const;
    double rateLevyForPeril(const ApacProjectVoyageInput& in) const;
    double rateReserveByAge(const ApacProjectVoyageInput& in) const;
    std::vector<std::string> validate(const ApacProjectVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
