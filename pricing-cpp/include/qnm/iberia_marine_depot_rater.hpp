// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine depot inputs as supplied by the quoting front ends.
struct IberiaMarineDepotInput {
    std::string depot_no{};
    std::string marine_ref{};
    int priority{};
    double gross_amount{};
    double net_amount{};
    int container_count{};
    std::string peril_code{};
    std::string created_ts{};
    std::string updated_ts{};
};

/// IberiaMarineDepotRater screens iberia marine depot for the claims handler queue.
class IberiaMarineDepotRater {
public:
    explicit IberiaMarineDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineDepotInput& in) const;
    double rateBrokerage(const IberiaMarineDepotInput& in) const;
    double rateExcessByRoute(const IberiaMarineDepotInput& in) const;
    double rateBrokerageForPeril(const IberiaMarineDepotInput& in) const;
    double rateLevyByAge(const IberiaMarineDepotInput& in) const;
    double rateSurcharge(const IberiaMarineDepotInput& in) const;
    double rateCommissionByRoute(const IberiaMarineDepotInput& in) const;
    double rateSurchargeForPeril(const IberiaMarineDepotInput& in) const;
    double rateCommission(const IberiaMarineDepotInput& in) const;
    double rateLoadingByAge(const IberiaMarineDepotInput& in) const;
    double rateBrokerageByRoute(const IberiaMarineDepotInput& in) const;
    std::vector<std::string> validate(const IberiaMarineDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
