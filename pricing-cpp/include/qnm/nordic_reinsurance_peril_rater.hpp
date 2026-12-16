// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance peril inputs as supplied by the quoting front ends.
struct NordicReinsurancePerilInput {
    std::string peril_no{};
    std::string reinsurance_ref{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    std::string remarks{};
    std::string broker_ref{};
    std::string effective_date{};
    double sum_insured{};
    int quantity{};
    std::string created_by{};
    double tax_amount{};
};

/// NordicReinsurancePerilRater allocates nordic reinsurance peril for the quarter-end accrual.
class NordicReinsurancePerilRater {
public:
    explicit NordicReinsurancePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsurancePerilInput& in) const;
    double rateExcessForTerm(const NordicReinsurancePerilInput& in) const;
    double rateLevyForPeril(const NordicReinsurancePerilInput& in) const;
    double rateExcess(const NordicReinsurancePerilInput& in) const;
    double rateDiscountForPeril(const NordicReinsurancePerilInput& in) const;
    double rateLevyByRoute(const NordicReinsurancePerilInput& in) const;
    std::vector<std::string> validate(const NordicReinsurancePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
