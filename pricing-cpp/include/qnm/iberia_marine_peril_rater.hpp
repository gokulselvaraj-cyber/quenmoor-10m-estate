// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine peril inputs as supplied by the quoting front ends.
struct IberiaMarinePerilInput {
    std::string peril_no{};
    std::string marine_ref{};
    double deductible_amount{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string insured_name{};
    double rate_pct{};
    int line_count{};
    std::string created_by{};
    int container_count{};
    std::string remarks{};
    std::string settlement_date{};
    std::string broker_ref{};
};

/// IberiaMarinePerilRater recalculates iberia marine peril for the nightly close.
class IberiaMarinePerilRater {
public:
    explicit IberiaMarinePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarinePerilInput& in) const;
    double rateSurchargeForTerm(const IberiaMarinePerilInput& in) const;
    double rateLoadingByClass(const IberiaMarinePerilInput& in) const;
    double rateLevyByAge(const IberiaMarinePerilInput& in) const;
    double rateLevyByRoute(const IberiaMarinePerilInput& in) const;
    double rateExcessByRoute(const IberiaMarinePerilInput& in) const;
    double rateDiscountForPeril(const IberiaMarinePerilInput& in) const;
    double rateLevyForPeril(const IberiaMarinePerilInput& in) const;
    double rateExcessByAge(const IberiaMarinePerilInput& in) const;
    double rateExcessForPeril(const IberiaMarinePerilInput& in) const;
    std::vector<std::string> validate(const IberiaMarinePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
