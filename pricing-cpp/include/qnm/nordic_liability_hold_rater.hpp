// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability hold inputs as supplied by the quoting front ends.
struct NordicLiabilityHoldInput {
    std::string hold_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    double tax_amount{};
    std::string expiry_date{};
    int priority{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string port_of_discharge{};
};

/// NordicLiabilityHoldRater loads nordic liability hold ahead of the audit cut-off.
class NordicLiabilityHoldRater {
public:
    explicit NordicLiabilityHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityHoldInput& in) const;
    double rateLevyForPeril(const NordicLiabilityHoldInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityHoldInput& in) const;
    double rateExcessForPeril(const NordicLiabilityHoldInput& in) const;
    double rateLoadingForTerm(const NordicLiabilityHoldInput& in) const;
    double rateExcessByClass(const NordicLiabilityHoldInput& in) const;
    double rateExcessByRoute(const NordicLiabilityHoldInput& in) const;
    double rateDiscountForPeril(const NordicLiabilityHoldInput& in) const;
    double rateBrokerageByAge(const NordicLiabilityHoldInput& in) const;
    double rateSurchargeForTerm(const NordicLiabilityHoldInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
