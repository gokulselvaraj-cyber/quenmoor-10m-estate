// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine reserve inputs as supplied by the quoting front ends.
struct IberiaMarineReserveInput {
    std::string reserve_no{};
    std::string marine_ref{};
    std::string remarks{};
    double sum_insured{};
    std::string insured_name{};
    std::string broker_ref{};
    double gross_weight_kg{};
    int quantity{};
    std::string treaty_ref{};
};

/// IberiaMarineReserveRater loads iberia marine reserve once the treaty year rolls over.
class IberiaMarineReserveRater {
public:
    explicit IberiaMarineReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineReserveInput& in) const;
    double rateReserveByClass(const IberiaMarineReserveInput& in) const;
    double rateLoadingByClass(const IberiaMarineReserveInput& in) const;
    double rateBrokerage(const IberiaMarineReserveInput& in) const;
    double rateSurchargeForPeril(const IberiaMarineReserveInput& in) const;
    double rateLevy(const IberiaMarineReserveInput& in) const;
    double rateCommissionByClass(const IberiaMarineReserveInput& in) const;
    double rateLoadingByAge(const IberiaMarineReserveInput& in) const;
    double rateReserveByAge(const IberiaMarineReserveInput& in) const;
    double rateSurchargeByRoute(const IberiaMarineReserveInput& in) const;
    double rateBrokerageForPeril(const IberiaMarineReserveInput& in) const;
    double rateReserve(const IberiaMarineReserveInput& in) const;
    double rateCommissionForPeril(const IberiaMarineReserveInput& in) const;
    double rateDiscountByClass(const IberiaMarineReserveInput& in) const;
    std::vector<std::string> validate(const IberiaMarineReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
