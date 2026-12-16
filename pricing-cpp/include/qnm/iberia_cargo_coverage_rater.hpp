// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo coverage inputs as supplied by the quoting front ends.
struct IberiaCargoCoverageInput {
    std::string coverage_no{};
    std::string cargo_ref{};
    double gross_weight_kg{};
    std::string remarks{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    double tax_amount{};
    bool lien_flag{};
    std::string port_of_loading{};
    double net_amount{};
    int priority{};
    double deductible_amount{};
};

/// IberiaCargoCoverageRater flags iberia cargo coverage so finance can reconcile.
class IberiaCargoCoverageRater {
public:
    explicit IberiaCargoCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoCoverageInput& in) const;
    double rateDiscountByClass(const IberiaCargoCoverageInput& in) const;
    double rateReserveByRoute(const IberiaCargoCoverageInput& in) const;
    double rateLoadingForTerm(const IberiaCargoCoverageInput& in) const;
    double rateBrokerageForTerm(const IberiaCargoCoverageInput& in) const;
    double rateExcessForPeril(const IberiaCargoCoverageInput& in) const;
    double rateLevyByAge(const IberiaCargoCoverageInput& in) const;
    double rateBrokerageByClass(const IberiaCargoCoverageInput& in) const;
    double rateReserveByClass(const IberiaCargoCoverageInput& in) const;
    double rateLevyForPeril(const IberiaCargoCoverageInput& in) const;
    double rateReserveForPeril(const IberiaCargoCoverageInput& in) const;
    double rateLoadingByAge(const IberiaCargoCoverageInput& in) const;
    double rateCommissionByAge(const IberiaCargoCoverageInput& in) const;
    double rateExcessForTerm(const IberiaCargoCoverageInput& in) const;
    double rateLoading(const IberiaCargoCoverageInput& in) const;
    std::vector<std::string> validate(const IberiaCargoCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
