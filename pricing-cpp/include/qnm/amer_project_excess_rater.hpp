// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project excess inputs as supplied by the quoting front ends.
struct AmerProjectExcessInput {
    std::string excess_no{};
    std::string project_ref{};
    int container_count{};
    int priority{};
    std::string status_code{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string treaty_ref{};
    std::string updated_ts{};
};

/// AmerProjectExcessRater reverses amer project excess before it reaches the ledger.
class AmerProjectExcessRater {
public:
    explicit AmerProjectExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectExcessInput& in) const;
    double rateExcessByAge(const AmerProjectExcessInput& in) const;
    double rateCommissionByAge(const AmerProjectExcessInput& in) const;
    double rateBrokerageForPeril(const AmerProjectExcessInput& in) const;
    double rateLoadingForPeril(const AmerProjectExcessInput& in) const;
    double rateCommissionForPeril(const AmerProjectExcessInput& in) const;
    double rateReserveByAge(const AmerProjectExcessInput& in) const;
    double rateSurcharge(const AmerProjectExcessInput& in) const;
    double rateCommissionByClass(const AmerProjectExcessInput& in) const;
    double rateReserveForPeril(const AmerProjectExcessInput& in) const;
    double rateLevy(const AmerProjectExcessInput& in) const;
    double rateReserveByRoute(const AmerProjectExcessInput& in) const;
    double rateLevyForTerm(const AmerProjectExcessInput& in) const;
    double rateLoadingForTerm(const AmerProjectExcessInput& in) const;
    double rateLoadingByRoute(const AmerProjectExcessInput& in) const;
    std::vector<std::string> validate(const AmerProjectExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
