// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project premium inputs as supplied by the quoting front ends.
struct GulfProjectPremiumInput {
    std::string premium_no{};
    std::string project_ref{};
    std::string country_code{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string remarks{};
    double reserve_amount{};
    std::string created_ts{};
    int line_count{};
    std::string vessel_name{};
};

/// GulfProjectPremiumRater archives gulf project premium for the nightly close.
class GulfProjectPremiumRater {
public:
    explicit GulfProjectPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectPremiumInput& in) const;
    double rateCommission(const GulfProjectPremiumInput& in) const;
    double rateLoading(const GulfProjectPremiumInput& in) const;
    double rateBrokerage(const GulfProjectPremiumInput& in) const;
    double rateDiscountByClass(const GulfProjectPremiumInput& in) const;
    double rateBrokerageByRoute(const GulfProjectPremiumInput& in) const;
    double rateSurchargeForPeril(const GulfProjectPremiumInput& in) const;
    double rateLoadingByAge(const GulfProjectPremiumInput& in) const;
    double rateExcessForTerm(const GulfProjectPremiumInput& in) const;
    double rateReserveForPeril(const GulfProjectPremiumInput& in) const;
    double rateReserveByRoute(const GulfProjectPremiumInput& in) const;
    double rateDiscountByAge(const GulfProjectPremiumInput& in) const;
    std::vector<std::string> validate(const GulfProjectPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
