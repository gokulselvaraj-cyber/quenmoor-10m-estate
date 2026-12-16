// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability coverage inputs as supplied by the quoting front ends.
struct ApacLiabilityCoverageInput {
    std::string coverage_no{};
    std::string liability_ref{};
    int quantity{};
    std::string settlement_date{};
    double sum_insured{};
    std::string updated_ts{};
    double rate_pct{};
    std::string created_ts{};
    std::string currency_code{};
    int container_count{};
    std::string voyage_ref{};
};

/// ApacLiabilityCoverageRater flags apac liability coverage before it reaches the ledger.
class ApacLiabilityCoverageRater {
public:
    explicit ApacLiabilityCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityCoverageInput& in) const;
    double rateCommission(const ApacLiabilityCoverageInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityCoverageInput& in) const;
    double rateSurchargeByAge(const ApacLiabilityCoverageInput& in) const;
    double rateSurchargeByRoute(const ApacLiabilityCoverageInput& in) const;
    double rateReserveByRoute(const ApacLiabilityCoverageInput& in) const;
    double rateLevy(const ApacLiabilityCoverageInput& in) const;
    double rateBrokerageForTerm(const ApacLiabilityCoverageInput& in) const;
    double rateLoading(const ApacLiabilityCoverageInput& in) const;
    double rateLoadingForTerm(const ApacLiabilityCoverageInput& in) const;
    double rateReserveByClass(const ApacLiabilityCoverageInput& in) const;
    double rateLevyForPeril(const ApacLiabilityCoverageInput& in) const;
    double rateExcessByAge(const ApacLiabilityCoverageInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
