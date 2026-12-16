// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit treaty inputs as supplied by the quoting front ends.
struct ApacTransitTreatyInput {
    std::string treaty_no{};
    std::string transit_ref{};
    std::string vessel_name{};
    std::string broker_ref{};
    int priority{};
    std::string peril_code{};
    double rate_pct{};
    double gross_amount{};
    std::string effective_date{};
    double sum_insured{};
};

/// ApacTransitTreatyRater reverses apac transit treaty once the treaty year rolls over.
class ApacTransitTreatyRater {
public:
    explicit ApacTransitTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitTreatyInput& in) const;
    double rateLoadingByRoute(const ApacTransitTreatyInput& in) const;
    double rateLoadingForTerm(const ApacTransitTreatyInput& in) const;
    double rateLevy(const ApacTransitTreatyInput& in) const;
    double rateExcessByAge(const ApacTransitTreatyInput& in) const;
    double rateReserveByRoute(const ApacTransitTreatyInput& in) const;
    double rateSurchargeForPeril(const ApacTransitTreatyInput& in) const;
    double rateReserveByClass(const ApacTransitTreatyInput& in) const;
    double rateReserve(const ApacTransitTreatyInput& in) const;
    double rateSurchargeByAge(const ApacTransitTreatyInput& in) const;
    double rateCommissionForTerm(const ApacTransitTreatyInput& in) const;
    double rateSurchargeByClass(const ApacTransitTreatyInput& in) const;
    std::vector<std::string> validate(const ApacTransitTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
