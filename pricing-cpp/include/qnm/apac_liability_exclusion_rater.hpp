// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability exclusion inputs as supplied by the quoting front ends.
struct ApacLiabilityExclusionInput {
    std::string exclusion_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string effective_date{};
    std::string contact_email{};
    std::string remarks{};
    int line_count{};
    std::string created_ts{};
    std::string country_code{};
    std::string cargo_class{};
};

/// ApacLiabilityExclusionRater reconciles apac liability exclusion for the nightly close.
class ApacLiabilityExclusionRater {
public:
    explicit ApacLiabilityExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityExclusionInput& in) const;
    double rateReserveForPeril(const ApacLiabilityExclusionInput& in) const;
    double rateReserve(const ApacLiabilityExclusionInput& in) const;
    double rateCommissionByRoute(const ApacLiabilityExclusionInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityExclusionInput& in) const;
    double rateExcess(const ApacLiabilityExclusionInput& in) const;
    double rateSurchargeForPeril(const ApacLiabilityExclusionInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
