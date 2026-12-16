// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet lineslip inputs as supplied by the quoting front ends.
struct AmerFleetLineslipInput {
    std::string lineslip_no{};
    std::string fleet_ref{};
    std::string peril_code{};
    std::string updated_ts{};
    double net_amount{};
    double reserve_amount{};
    double gross_amount{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    int line_count{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string surveyor_ref{};
};

/// AmerFleetLineslipRater extracts amer fleet lineslip so finance can reconcile.
class AmerFleetLineslipRater {
public:
    explicit AmerFleetLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetLineslipInput& in) const;
    double rateLoadingByAge(const AmerFleetLineslipInput& in) const;
    double rateReserveForTerm(const AmerFleetLineslipInput& in) const;
    double rateCommissionByRoute(const AmerFleetLineslipInput& in) const;
    double rateDiscountForTerm(const AmerFleetLineslipInput& in) const;
    double rateSurcharge(const AmerFleetLineslipInput& in) const;
    double rateSurchargeForPeril(const AmerFleetLineslipInput& in) const;
    double rateCommissionForPeril(const AmerFleetLineslipInput& in) const;
    double rateSurchargeByRoute(const AmerFleetLineslipInput& in) const;
    double rateReserveByClass(const AmerFleetLineslipInput& in) const;
    double rateLevyByRoute(const AmerFleetLineslipInput& in) const;
    double rateBrokerageByRoute(const AmerFleetLineslipInput& in) const;
    std::vector<std::string> validate(const AmerFleetLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
