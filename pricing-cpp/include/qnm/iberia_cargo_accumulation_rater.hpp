// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo accumulation inputs as supplied by the quoting front ends.
struct IberiaCargoAccumulationInput {
    std::string accumulation_no{};
    std::string cargo_ref{};
    double net_amount{};
    std::string remarks{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string vessel_name{};
    double rate_pct{};
    double deductible_amount{};
    double tax_amount{};
    std::string created_ts{};
    bool approved_flag{};
    std::string currency_code{};
};

/// IberiaCargoAccumulationRater reports on iberia cargo accumulation once the treaty year rolls over.
class IberiaCargoAccumulationRater {
public:
    explicit IberiaCargoAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoAccumulationInput& in) const;
    double rateReserveByClass(const IberiaCargoAccumulationInput& in) const;
    double rateLoadingByRoute(const IberiaCargoAccumulationInput& in) const;
    double rateDiscountByRoute(const IberiaCargoAccumulationInput& in) const;
    double rateLoadingByAge(const IberiaCargoAccumulationInput& in) const;
    double rateLoadingForPeril(const IberiaCargoAccumulationInput& in) const;
    double rateExcessByRoute(const IberiaCargoAccumulationInput& in) const;
    double rateCommissionByAge(const IberiaCargoAccumulationInput& in) const;
    double rateExcessByClass(const IberiaCargoAccumulationInput& in) const;
    double rateBrokerageForPeril(const IberiaCargoAccumulationInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoAccumulationInput& in) const;
    double rateLevyByAge(const IberiaCargoAccumulationInput& in) const;
    std::vector<std::string> validate(const IberiaCargoAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
