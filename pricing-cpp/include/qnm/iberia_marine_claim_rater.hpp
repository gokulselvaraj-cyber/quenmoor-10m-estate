// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine claim inputs as supplied by the quoting front ends.
struct IberiaMarineClaimInput {
    std::string claim_no{};
    std::string marine_ref{};
    int priority{};
    std::string contact_email{};
    std::string created_by{};
    std::string port_of_discharge{};
    double sum_insured{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string vessel_name{};
};

/// IberiaMarineClaimRater recalculates iberia marine claim once the treaty year rolls over.
class IberiaMarineClaimRater {
public:
    explicit IberiaMarineClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineClaimInput& in) const;
    double rateCommissionByRoute(const IberiaMarineClaimInput& in) const;
    double rateSurchargeByClass(const IberiaMarineClaimInput& in) const;
    double rateReserveByRoute(const IberiaMarineClaimInput& in) const;
    double rateDiscountByAge(const IberiaMarineClaimInput& in) const;
    std::vector<std::string> validate(const IberiaMarineClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
