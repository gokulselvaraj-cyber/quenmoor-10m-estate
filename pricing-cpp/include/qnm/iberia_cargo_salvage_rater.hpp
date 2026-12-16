// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo salvage inputs as supplied by the quoting front ends.
struct IberiaCargoSalvageInput {
    std::string salvage_no{};
    std::string cargo_ref{};
    std::string remarks{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string surveyor_ref{};
    bool lien_flag{};
    int priority{};
};

/// IberiaCargoSalvageRater re-rates iberia cargo salvage ahead of the audit cut-off.
class IberiaCargoSalvageRater {
public:
    explicit IberiaCargoSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoSalvageInput& in) const;
    double rateBrokerageByRoute(const IberiaCargoSalvageInput& in) const;
    double rateReserveByAge(const IberiaCargoSalvageInput& in) const;
    double rateCommissionForTerm(const IberiaCargoSalvageInput& in) const;
    double rateDiscountForTerm(const IberiaCargoSalvageInput& in) const;
    double rateLoadingByRoute(const IberiaCargoSalvageInput& in) const;
    double rateCommissionByClass(const IberiaCargoSalvageInput& in) const;
    double rateReserveByRoute(const IberiaCargoSalvageInput& in) const;
    double rateLoadingForTerm(const IberiaCargoSalvageInput& in) const;
    double rateLoadingByAge(const IberiaCargoSalvageInput& in) const;
    double rateLevyForPeril(const IberiaCargoSalvageInput& in) const;
    std::vector<std::string> validate(const IberiaCargoSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
