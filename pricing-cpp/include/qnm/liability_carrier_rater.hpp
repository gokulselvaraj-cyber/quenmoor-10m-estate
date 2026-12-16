// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability carrier inputs as supplied by the quoting front ends.
struct LiabilityCarrierInput {
    std::string carrier_no{};
    std::string liability_ref{};
    double rate_pct{};
    std::string effective_date{};
    double net_amount{};
    std::string currency_code{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string peril_code{};
};

/// LiabilityCarrierRater reverses liability carrier for the claims handler queue.
class LiabilityCarrierRater {
public:
    explicit LiabilityCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityCarrierInput& in) const;
    double rateBrokerageForTerm(const LiabilityCarrierInput& in) const;
    double rateBrokerageByClass(const LiabilityCarrierInput& in) const;
    double rateCommissionForPeril(const LiabilityCarrierInput& in) const;
    double rateLoading(const LiabilityCarrierInput& in) const;
    double rateLoadingByClass(const LiabilityCarrierInput& in) const;
    std::vector<std::string> validate(const LiabilityCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
