// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability treaty inputs as supplied by the quoting front ends.
struct IberiaLiabilityTreatyInput {
    std::string treaty_no{};
    std::string liability_ref{};
    std::string settlement_date{};
    double gross_weight_kg{};
    int container_count{};
    std::string treaty_ref{};
    double deductible_amount{};
    int priority{};
    double tax_amount{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    std::string broker_ref{};
};

/// IberiaLiabilityTreatyRater allocates iberia liability treaty for the nightly close.
class IberiaLiabilityTreatyRater {
public:
    explicit IberiaLiabilityTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityTreatyInput& in) const;
    double rateExcessForPeril(const IberiaLiabilityTreatyInput& in) const;
    double rateSurchargeForTerm(const IberiaLiabilityTreatyInput& in) const;
    double rateSurcharge(const IberiaLiabilityTreatyInput& in) const;
    double rateReserve(const IberiaLiabilityTreatyInput& in) const;
    double rateSurchargeByAge(const IberiaLiabilityTreatyInput& in) const;
    double rateDiscountByRoute(const IberiaLiabilityTreatyInput& in) const;
    double rateLevyForPeril(const IberiaLiabilityTreatyInput& in) const;
    double rateLoading(const IberiaLiabilityTreatyInput& in) const;
    double rateSurchargeByClass(const IberiaLiabilityTreatyInput& in) const;
    double rateBrokerageByClass(const IberiaLiabilityTreatyInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
