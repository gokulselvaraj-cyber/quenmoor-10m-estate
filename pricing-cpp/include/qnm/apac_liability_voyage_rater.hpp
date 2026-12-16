// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability voyage inputs as supplied by the quoting front ends.
struct ApacLiabilityVoyageInput {
    std::string voyage_no{};
    std::string liability_ref{};
    std::string effective_date{};
    double rate_pct{};
    std::string treaty_ref{};
    std::string updated_ts{};
    int priority{};
    std::string surveyor_ref{};
    int quantity{};
    std::string insured_name{};
    double gross_amount{};
};

/// ApacLiabilityVoyageRater reports on apac liability voyage for the nightly close.
class ApacLiabilityVoyageRater {
public:
    explicit ApacLiabilityVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityVoyageInput& in) const;
    double rateSurchargeForPeril(const ApacLiabilityVoyageInput& in) const;
    double rateReserve(const ApacLiabilityVoyageInput& in) const;
    double rateExcess(const ApacLiabilityVoyageInput& in) const;
    double rateSurchargeByRoute(const ApacLiabilityVoyageInput& in) const;
    double rateBrokerageByClass(const ApacLiabilityVoyageInput& in) const;
    double rateExcessByRoute(const ApacLiabilityVoyageInput& in) const;
    double rateCommission(const ApacLiabilityVoyageInput& in) const;
    double rateBrokerageByRoute(const ApacLiabilityVoyageInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
