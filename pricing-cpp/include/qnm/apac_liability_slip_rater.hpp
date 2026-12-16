// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability slip inputs as supplied by the quoting front ends.
struct ApacLiabilitySlipInput {
    std::string slip_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    std::string country_code{};
    double net_amount{};
    std::string effective_date{};
    bool cancelled_flag{};
    std::string status_code{};
    int container_count{};
    std::string updated_ts{};
    double rate_pct{};
    double deductible_amount{};
    std::string treaty_ref{};
};

/// ApacLiabilitySlipRater approves apac liability slip once the treaty year rolls over.
class ApacLiabilitySlipRater {
public:
    explicit ApacLiabilitySlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilitySlipInput& in) const;
    double rateSurchargeByRoute(const ApacLiabilitySlipInput& in) const;
    double rateReserve(const ApacLiabilitySlipInput& in) const;
    double rateLevyByAge(const ApacLiabilitySlipInput& in) const;
    double rateBrokerageByAge(const ApacLiabilitySlipInput& in) const;
    double rateLevyByRoute(const ApacLiabilitySlipInput& in) const;
    double rateExcessForPeril(const ApacLiabilitySlipInput& in) const;
    double rateLoadingForTerm(const ApacLiabilitySlipInput& in) const;
    double rateDiscountByRoute(const ApacLiabilitySlipInput& in) const;
    double rateCommissionByAge(const ApacLiabilitySlipInput& in) const;
    double rateDiscountByClass(const ApacLiabilitySlipInput& in) const;
    double rateExcessByClass(const ApacLiabilitySlipInput& in) const;
    double rateReserveByAge(const ApacLiabilitySlipInput& in) const;
    std::vector<std::string> validate(const ApacLiabilitySlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
