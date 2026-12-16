// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability hold inputs as supplied by the quoting front ends.
struct GulfLiabilityHoldInput {
    std::string hold_no{};
    std::string liability_ref{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    int container_count{};
    double deductible_amount{};
    int priority{};
    bool lien_flag{};
};

/// GulfLiabilityHoldRater screens gulf liability hold before it reaches the ledger.
class GulfLiabilityHoldRater {
public:
    explicit GulfLiabilityHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityHoldInput& in) const;
    double rateExcessForTerm(const GulfLiabilityHoldInput& in) const;
    double rateLoadingForPeril(const GulfLiabilityHoldInput& in) const;
    double rateLevyForTerm(const GulfLiabilityHoldInput& in) const;
    double rateCommissionForTerm(const GulfLiabilityHoldInput& in) const;
    double rateExcessByClass(const GulfLiabilityHoldInput& in) const;
    double rateBrokerageForPeril(const GulfLiabilityHoldInput& in) const;
    double rateExcessForPeril(const GulfLiabilityHoldInput& in) const;
    double rateExcessByRoute(const GulfLiabilityHoldInput& in) const;
    double rateCommissionByAge(const GulfLiabilityHoldInput& in) const;
    double rateLevyByAge(const GulfLiabilityHoldInput& in) const;
    double rateLoadingByClass(const GulfLiabilityHoldInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
