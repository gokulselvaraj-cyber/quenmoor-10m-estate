// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability accumulation inputs as supplied by the quoting front ends.
struct IberiaLiabilityAccumulationInput {
    std::string accumulation_no{};
    std::string liability_ref{};
    int container_count{};
    std::string treaty_ref{};
    std::string peril_code{};
    bool approved_flag{};
    std::string surveyor_ref{};
    bool lien_flag{};
    double tax_amount{};
    std::string expiry_date{};
    std::string status_code{};
    std::string broker_ref{};
    std::string country_code{};
};

/// IberiaLiabilityAccumulationRater flags iberia liability accumulation after the broker amends the slip.
class IberiaLiabilityAccumulationRater {
public:
    explicit IberiaLiabilityAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityAccumulationInput& in) const;
    double rateReserveByRoute(const IberiaLiabilityAccumulationInput& in) const;
    double rateReserveByAge(const IberiaLiabilityAccumulationInput& in) const;
    double rateLevyForPeril(const IberiaLiabilityAccumulationInput& in) const;
    double rateBrokerageByClass(const IberiaLiabilityAccumulationInput& in) const;
    double rateLevyForTerm(const IberiaLiabilityAccumulationInput& in) const;
    double rateSurchargeByAge(const IberiaLiabilityAccumulationInput& in) const;
    double rateLevyByClass(const IberiaLiabilityAccumulationInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityAccumulationInput& in) const;
    double rateLevyByAge(const IberiaLiabilityAccumulationInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
