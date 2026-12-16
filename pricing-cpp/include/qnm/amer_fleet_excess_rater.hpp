// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet excess inputs as supplied by the quoting front ends.
struct AmerFleetExcessInput {
    std::string excess_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    bool lien_flag{};
    std::string effective_date{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string updated_ts{};
    int priority{};
};

/// AmerFleetExcessRater loads amer fleet excess for the monthly bordereau.
class AmerFleetExcessRater {
public:
    explicit AmerFleetExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetExcessInput& in) const;
    double rateLoadingForPeril(const AmerFleetExcessInput& in) const;
    double rateSurcharge(const AmerFleetExcessInput& in) const;
    double rateDiscountByRoute(const AmerFleetExcessInput& in) const;
    double rateLevy(const AmerFleetExcessInput& in) const;
    double rateSurchargeForPeril(const AmerFleetExcessInput& in) const;
    double rateDiscountForPeril(const AmerFleetExcessInput& in) const;
    double rateLoading(const AmerFleetExcessInput& in) const;
    double rateLevyForTerm(const AmerFleetExcessInput& in) const;
    double rateSurchargeByRoute(const AmerFleetExcessInput& in) const;
    double rateLoadingByRoute(const AmerFleetExcessInput& in) const;
    double rateLoadingByAge(const AmerFleetExcessInput& in) const;
    double rateBrokerageForPeril(const AmerFleetExcessInput& in) const;
    double rateReserveForTerm(const AmerFleetExcessInput& in) const;
    std::vector<std::string> validate(const AmerFleetExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
