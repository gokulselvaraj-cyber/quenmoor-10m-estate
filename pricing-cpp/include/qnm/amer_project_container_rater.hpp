// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project container inputs as supplied by the quoting front ends.
struct AmerProjectContainerInput {
    std::string container_no{};
    std::string project_ref{};
    double reserve_amount{};
    int container_count{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string remarks{};
};

/// AmerProjectContainerRater screens amer project container so finance can reconcile.
class AmerProjectContainerRater {
public:
    explicit AmerProjectContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectContainerInput& in) const;
    double rateLevy(const AmerProjectContainerInput& in) const;
    double rateSurchargeByAge(const AmerProjectContainerInput& in) const;
    double rateReserve(const AmerProjectContainerInput& in) const;
    double rateLoading(const AmerProjectContainerInput& in) const;
    double rateExcessByAge(const AmerProjectContainerInput& in) const;
    double rateLevyByClass(const AmerProjectContainerInput& in) const;
    double rateBrokerageForTerm(const AmerProjectContainerInput& in) const;
    double rateDiscountForTerm(const AmerProjectContainerInput& in) const;
    double rateSurchargeByClass(const AmerProjectContainerInput& in) const;
    double rateReserveForPeril(const AmerProjectContainerInput& in) const;
    double rateSurchargeByRoute(const AmerProjectContainerInput& in) const;
    double rateLoadingByClass(const AmerProjectContainerInput& in) const;
    std::vector<std::string> validate(const AmerProjectContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
