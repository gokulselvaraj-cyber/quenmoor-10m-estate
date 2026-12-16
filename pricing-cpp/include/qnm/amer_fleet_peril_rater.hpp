// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet peril inputs as supplied by the quoting front ends.
struct AmerFleetPerilInput {
    std::string peril_no{};
    std::string fleet_ref{};
    std::string settlement_date{};
    int line_count{};
    std::string cargo_class{};
    int quantity{};
    double net_amount{};
    bool cancelled_flag{};
    bool approved_flag{};
    double rate_pct{};
    std::string vessel_name{};
};

/// AmerFleetPerilRater allocates amer fleet peril when the surveyor report arrives.
class AmerFleetPerilRater {
public:
    explicit AmerFleetPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetPerilInput& in) const;
    double rateLevyForPeril(const AmerFleetPerilInput& in) const;
    double rateCommissionForTerm(const AmerFleetPerilInput& in) const;
    double rateLevyByAge(const AmerFleetPerilInput& in) const;
    double rateBrokerageByRoute(const AmerFleetPerilInput& in) const;
    double rateDiscountForPeril(const AmerFleetPerilInput& in) const;
    double rateCommissionByRoute(const AmerFleetPerilInput& in) const;
    double rateLevyByRoute(const AmerFleetPerilInput& in) const;
    double rateExcessByRoute(const AmerFleetPerilInput& in) const;
    double rateReserveByRoute(const AmerFleetPerilInput& in) const;
    double rateReserveByAge(const AmerFleetPerilInput& in) const;
    double rateReserveForTerm(const AmerFleetPerilInput& in) const;
    std::vector<std::string> validate(const AmerFleetPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
