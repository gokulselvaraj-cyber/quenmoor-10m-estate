// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability carrier inputs as supplied by the quoting front ends.
struct ApacLiabilityCarrierInput {
    std::string carrier_no{};
    std::string liability_ref{};
    std::string insured_name{};
    int priority{};
    double rate_pct{};
    std::string remarks{};
    std::string peril_code{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    double net_amount{};
    bool lien_flag{};
};

/// ApacLiabilityCarrierRater recalculates apac liability carrier after the broker amends the slip.
class ApacLiabilityCarrierRater {
public:
    explicit ApacLiabilityCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityCarrierInput& in) const;
    double rateReserveForPeril(const ApacLiabilityCarrierInput& in) const;
    double rateDiscountForPeril(const ApacLiabilityCarrierInput& in) const;
    double rateBrokerage(const ApacLiabilityCarrierInput& in) const;
    double rateReserveByRoute(const ApacLiabilityCarrierInput& in) const;
    double rateLevyForPeril(const ApacLiabilityCarrierInput& in) const;
    double rateLoading(const ApacLiabilityCarrierInput& in) const;
    double rateBrokerageByClass(const ApacLiabilityCarrierInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityCarrierInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
