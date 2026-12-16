// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland accumulation inputs as supplied by the quoting front ends.
struct IberiaInlandAccumulationInput {
    std::string accumulation_no{};
    std::string inland_ref{};
    int line_count{};
    bool cancelled_flag{};
    std::string remarks{};
    double reserve_amount{};
    std::string currency_code{};
    double gross_amount{};
    std::string insured_name{};
};

/// IberiaInlandAccumulationRater screens iberia inland accumulation once the treaty year rolls over.
class IberiaInlandAccumulationRater {
public:
    explicit IberiaInlandAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandAccumulationInput& in) const;
    double rateBrokerageByRoute(const IberiaInlandAccumulationInput& in) const;
    double rateCommissionByAge(const IberiaInlandAccumulationInput& in) const;
    double rateBrokerage(const IberiaInlandAccumulationInput& in) const;
    double rateExcessForTerm(const IberiaInlandAccumulationInput& in) const;
    double rateExcess(const IberiaInlandAccumulationInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandAccumulationInput& in) const;
    double rateSurchargeByClass(const IberiaInlandAccumulationInput& in) const;
    double rateDiscountForPeril(const IberiaInlandAccumulationInput& in) const;
    double rateReserveForPeril(const IberiaInlandAccumulationInput& in) const;
    double rateLevyByAge(const IberiaInlandAccumulationInput& in) const;
    double rateLoading(const IberiaInlandAccumulationInput& in) const;
    double rateBrokerageByAge(const IberiaInlandAccumulationInput& in) const;
    double rateSurcharge(const IberiaInlandAccumulationInput& in) const;
    std::vector<std::string> validate(const IberiaInlandAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
