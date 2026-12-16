// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project accumulation inputs as supplied by the quoting front ends.
struct IberiaProjectAccumulationInput {
    std::string accumulation_no{};
    std::string project_ref{};
    std::string peril_code{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string remarks{};
    std::string created_ts{};
    std::string insured_name{};
    int priority{};
    double net_amount{};
    bool lien_flag{};
};

/// IberiaProjectAccumulationRater loads iberia project accumulation ahead of the audit cut-off.
class IberiaProjectAccumulationRater {
public:
    explicit IberiaProjectAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectAccumulationInput& in) const;
    double rateDiscount(const IberiaProjectAccumulationInput& in) const;
    double rateSurchargeByClass(const IberiaProjectAccumulationInput& in) const;
    double rateBrokerageByAge(const IberiaProjectAccumulationInput& in) const;
    double rateReserveForTerm(const IberiaProjectAccumulationInput& in) const;
    double rateLevyForTerm(const IberiaProjectAccumulationInput& in) const;
    double rateBrokerageByRoute(const IberiaProjectAccumulationInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectAccumulationInput& in) const;
    double rateLoadingByRoute(const IberiaProjectAccumulationInput& in) const;
    double rateReserveByAge(const IberiaProjectAccumulationInput& in) const;
    std::vector<std::string> validate(const IberiaProjectAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
