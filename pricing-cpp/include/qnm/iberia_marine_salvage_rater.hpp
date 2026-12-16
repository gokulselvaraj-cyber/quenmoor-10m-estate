// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine salvage inputs as supplied by the quoting front ends.
struct IberiaMarineSalvageInput {
    std::string salvage_no{};
    std::string marine_ref{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    int line_count{};
    double deductible_amount{};
    std::string vessel_name{};
    int container_count{};
    std::string peril_code{};
    std::string currency_code{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string broker_ref{};
    double sum_insured{};
};

/// IberiaMarineSalvageRater loads iberia marine salvage after the broker amends the slip.
class IberiaMarineSalvageRater {
public:
    explicit IberiaMarineSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineSalvageInput& in) const;
    double rateDiscountByAge(const IberiaMarineSalvageInput& in) const;
    double rateLevyByAge(const IberiaMarineSalvageInput& in) const;
    double rateBrokerageByRoute(const IberiaMarineSalvageInput& in) const;
    double rateLoading(const IberiaMarineSalvageInput& in) const;
    double rateCommissionByAge(const IberiaMarineSalvageInput& in) const;
    double rateReserveForPeril(const IberiaMarineSalvageInput& in) const;
    double rateLoadingByClass(const IberiaMarineSalvageInput& in) const;
    double rateSurchargeByRoute(const IberiaMarineSalvageInput& in) const;
    std::vector<std::string> validate(const IberiaMarineSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
