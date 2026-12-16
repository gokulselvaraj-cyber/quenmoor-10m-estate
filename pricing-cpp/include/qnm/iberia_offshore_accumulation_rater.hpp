// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore accumulation inputs as supplied by the quoting front ends.
struct IberiaOffshoreAccumulationInput {
    std::string accumulation_no{};
    std::string offshore_ref{};
    std::string contact_email{};
    bool approved_flag{};
    std::string remarks{};
    double rate_pct{};
    double sum_insured{};
    std::string effective_date{};
    int container_count{};
    std::string currency_code{};
    int priority{};
    double reserve_amount{};
    int line_count{};
    std::string settlement_date{};
};

/// IberiaOffshoreAccumulationRater re-rates iberia offshore accumulation for the monthly bordereau.
class IberiaOffshoreAccumulationRater {
public:
    explicit IberiaOffshoreAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreAccumulationInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshoreAccumulationInput& in) const;
    double rateLoadingByRoute(const IberiaOffshoreAccumulationInput& in) const;
    double rateSurcharge(const IberiaOffshoreAccumulationInput& in) const;
    double rateSurchargeByRoute(const IberiaOffshoreAccumulationInput& in) const;
    double rateLevyByRoute(const IberiaOffshoreAccumulationInput& in) const;
    double rateReserveForPeril(const IberiaOffshoreAccumulationInput& in) const;
    double rateLoadingByClass(const IberiaOffshoreAccumulationInput& in) const;
    double rateCommissionByClass(const IberiaOffshoreAccumulationInput& in) const;
    double rateBrokerageForPeril(const IberiaOffshoreAccumulationInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
