// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance salvage inputs as supplied by the quoting front ends.
struct IberiaReinsuranceSalvageInput {
    std::string salvage_no{};
    std::string reinsurance_ref{};
    int priority{};
    std::string vessel_name{};
    int container_count{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    double net_amount{};
    double tax_amount{};
    int quantity{};
    bool approved_flag{};
    double rate_pct{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
};

/// IberiaReinsuranceSalvageRater validates iberia reinsurance salvage once the treaty year rolls over.
class IberiaReinsuranceSalvageRater {
public:
    explicit IberiaReinsuranceSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceSalvageInput& in) const;
    double rateDiscountByClass(const IberiaReinsuranceSalvageInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceSalvageInput& in) const;
    double rateLoading(const IberiaReinsuranceSalvageInput& in) const;
    double rateSurchargeForTerm(const IberiaReinsuranceSalvageInput& in) const;
    double rateLevyByClass(const IberiaReinsuranceSalvageInput& in) const;
    double rateSurchargeForPeril(const IberiaReinsuranceSalvageInput& in) const;
    double rateDiscountByRoute(const IberiaReinsuranceSalvageInput& in) const;
    double rateDiscount(const IberiaReinsuranceSalvageInput& in) const;
    double rateLevyForTerm(const IberiaReinsuranceSalvageInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
