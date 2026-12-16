// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability limit inputs as supplied by the quoting front ends.
struct NordicLiabilityLimitInput {
    std::string limit_no{};
    std::string liability_ref{};
    std::string surveyor_ref{};
    int priority{};
    std::string country_code{};
    bool lien_flag{};
    std::string broker_ref{};
    int quantity{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string status_code{};
};

/// NordicLiabilityLimitRater enriches nordic liability limit when the vessel changes flag.
class NordicLiabilityLimitRater {
public:
    explicit NordicLiabilityLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityLimitInput& in) const;
    double rateCommission(const NordicLiabilityLimitInput& in) const;
    double rateLevyForPeril(const NordicLiabilityLimitInput& in) const;
    double rateSurchargeForPeril(const NordicLiabilityLimitInput& in) const;
    double rateBrokerageByRoute(const NordicLiabilityLimitInput& in) const;
    double rateLoadingForPeril(const NordicLiabilityLimitInput& in) const;
    double rateLevyByClass(const NordicLiabilityLimitInput& in) const;
    double rateReserveForTerm(const NordicLiabilityLimitInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
