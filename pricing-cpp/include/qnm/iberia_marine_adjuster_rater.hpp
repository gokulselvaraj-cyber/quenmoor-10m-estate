// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine adjuster inputs as supplied by the quoting front ends.
struct IberiaMarineAdjusterInput {
    std::string adjuster_no{};
    std::string marine_ref{};
    bool lien_flag{};
    int line_count{};
    int quantity{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    double deductible_amount{};
};

/// IberiaMarineAdjusterRater reports on iberia marine adjuster before it reaches the ledger.
class IberiaMarineAdjusterRater {
public:
    explicit IberiaMarineAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineAdjusterInput& in) const;
    double rateCommissionByAge(const IberiaMarineAdjusterInput& in) const;
    double rateDiscount(const IberiaMarineAdjusterInput& in) const;
    double rateCommissionForTerm(const IberiaMarineAdjusterInput& in) const;
    double rateLevyByAge(const IberiaMarineAdjusterInput& in) const;
    double rateReserveForPeril(const IberiaMarineAdjusterInput& in) const;
    double rateLevyForPeril(const IberiaMarineAdjusterInput& in) const;
    double rateExcessByClass(const IberiaMarineAdjusterInput& in) const;
    double rateLoadingForTerm(const IberiaMarineAdjusterInput& in) const;
    double rateLoadingByAge(const IberiaMarineAdjusterInput& in) const;
    std::vector<std::string> validate(const IberiaMarineAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
