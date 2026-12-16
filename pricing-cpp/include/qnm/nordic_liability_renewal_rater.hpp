// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability renewal inputs as supplied by the quoting front ends.
struct NordicLiabilityRenewalInput {
    std::string renewal_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    std::string status_code{};
    double tax_amount{};
    std::string remarks{};
    std::string insured_name{};
    std::string cargo_class{};
    int container_count{};
    double gross_weight_kg{};
};

/// NordicLiabilityRenewalRater posts nordic liability renewal so finance can reconcile.
class NordicLiabilityRenewalRater {
public:
    explicit NordicLiabilityRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityRenewalInput& in) const;
    double rateExcessByRoute(const NordicLiabilityRenewalInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityRenewalInput& in) const;
    double rateReserveForPeril(const NordicLiabilityRenewalInput& in) const;
    double rateBrokerageByAge(const NordicLiabilityRenewalInput& in) const;
    double rateLoadingByAge(const NordicLiabilityRenewalInput& in) const;
    double rateCommissionForPeril(const NordicLiabilityRenewalInput& in) const;
    double rateReserveByRoute(const NordicLiabilityRenewalInput& in) const;
    double rateCommission(const NordicLiabilityRenewalInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
