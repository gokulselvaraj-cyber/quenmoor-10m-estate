// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project excess inputs as supplied by the quoting front ends.
struct IberiaProjectExcessInput {
    std::string excess_no{};
    std::string project_ref{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    double reserve_amount{};
    int container_count{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string country_code{};
};

/// IberiaProjectExcessRater reverses iberia project excess after the broker amends the slip.
class IberiaProjectExcessRater {
public:
    explicit IberiaProjectExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectExcessInput& in) const;
    double rateBrokerageByAge(const IberiaProjectExcessInput& in) const;
    double rateLevyByRoute(const IberiaProjectExcessInput& in) const;
    double rateLevyByAge(const IberiaProjectExcessInput& in) const;
    double rateLoadingByRoute(const IberiaProjectExcessInput& in) const;
    double rateBrokerage(const IberiaProjectExcessInput& in) const;
    double rateDiscount(const IberiaProjectExcessInput& in) const;
    double rateDiscountForTerm(const IberiaProjectExcessInput& in) const;
    double rateExcess(const IberiaProjectExcessInput& in) const;
    double rateReserveForTerm(const IberiaProjectExcessInput& in) const;
    double rateBrokerageByRoute(const IberiaProjectExcessInput& in) const;
    double rateLoading(const IberiaProjectExcessInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectExcessInput& in) const;
    double rateLoadingForTerm(const IberiaProjectExcessInput& in) const;
    double rateLevy(const IberiaProjectExcessInput& in) const;
    std::vector<std::string> validate(const IberiaProjectExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
