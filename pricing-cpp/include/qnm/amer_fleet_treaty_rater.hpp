// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet treaty inputs as supplied by the quoting front ends.
struct AmerFleetTreatyInput {
    std::string treaty_no{};
    std::string fleet_ref{};
    std::string surveyor_ref{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string remarks{};
    std::string peril_code{};
    std::string updated_ts{};
    bool approved_flag{};
    double net_amount{};
    std::string port_of_loading{};
    double rate_pct{};
    bool cancelled_flag{};
};

/// AmerFleetTreatyRater approves amer fleet treaty ahead of the audit cut-off.
class AmerFleetTreatyRater {
public:
    explicit AmerFleetTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetTreatyInput& in) const;
    double rateCommissionByAge(const AmerFleetTreatyInput& in) const;
    double rateLoadingForTerm(const AmerFleetTreatyInput& in) const;
    double rateSurcharge(const AmerFleetTreatyInput& in) const;
    double rateReserveForTerm(const AmerFleetTreatyInput& in) const;
    double rateSurchargeByRoute(const AmerFleetTreatyInput& in) const;
    double rateDiscountForTerm(const AmerFleetTreatyInput& in) const;
    double rateSurchargeByAge(const AmerFleetTreatyInput& in) const;
    double rateLoadingByAge(const AmerFleetTreatyInput& in) const;
    double rateReserve(const AmerFleetTreatyInput& in) const;
    double rateLevy(const AmerFleetTreatyInput& in) const;
    double rateExcessForPeril(const AmerFleetTreatyInput& in) const;
    double rateDiscountForPeril(const AmerFleetTreatyInput& in) const;
    double rateDiscountByRoute(const AmerFleetTreatyInput& in) const;
    double rateCommissionForTerm(const AmerFleetTreatyInput& in) const;
    std::vector<std::string> validate(const AmerFleetTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
