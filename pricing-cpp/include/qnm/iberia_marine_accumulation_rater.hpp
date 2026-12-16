// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine accumulation inputs as supplied by the quoting front ends.
struct IberiaMarineAccumulationInput {
    std::string accumulation_no{};
    std::string marine_ref{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string peril_code{};
    std::string updated_ts{};
    bool approved_flag{};
    int container_count{};
    std::string insured_name{};
    double net_amount{};
    double tax_amount{};
    std::string expiry_date{};
};

/// IberiaMarineAccumulationRater flags iberia marine accumulation when the surveyor report arrives.
class IberiaMarineAccumulationRater {
public:
    explicit IberiaMarineAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineAccumulationInput& in) const;
    double rateReserveForTerm(const IberiaMarineAccumulationInput& in) const;
    double rateCommissionByRoute(const IberiaMarineAccumulationInput& in) const;
    double rateLevy(const IberiaMarineAccumulationInput& in) const;
    double rateExcessForTerm(const IberiaMarineAccumulationInput& in) const;
    std::vector<std::string> validate(const IberiaMarineAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
