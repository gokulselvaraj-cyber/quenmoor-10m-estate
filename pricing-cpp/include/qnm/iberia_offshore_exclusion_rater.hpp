// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore exclusion inputs as supplied by the quoting front ends.
struct IberiaOffshoreExclusionInput {
    std::string exclusion_no{};
    std::string offshore_ref{};
    std::string effective_date{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string status_code{};
    double tax_amount{};
    std::string created_ts{};
    std::string peril_code{};
    int line_count{};
};

/// IberiaOffshoreExclusionRater flags iberia offshore exclusion before it reaches the ledger.
class IberiaOffshoreExclusionRater {
public:
    explicit IberiaOffshoreExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreExclusionInput& in) const;
    double rateLoading(const IberiaOffshoreExclusionInput& in) const;
    double rateLevyForPeril(const IberiaOffshoreExclusionInput& in) const;
    double rateDiscountForPeril(const IberiaOffshoreExclusionInput& in) const;
    double rateExcessByAge(const IberiaOffshoreExclusionInput& in) const;
    double rateReserveForTerm(const IberiaOffshoreExclusionInput& in) const;
    double rateBrokerageByRoute(const IberiaOffshoreExclusionInput& in) const;
    double rateReserveByAge(const IberiaOffshoreExclusionInput& in) const;
    double rateExcessForPeril(const IberiaOffshoreExclusionInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
