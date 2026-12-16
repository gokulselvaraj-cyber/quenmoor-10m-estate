// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project lineslip inputs as supplied by the quoting front ends.
struct AmerProjectLineslipInput {
    std::string lineslip_no{};
    std::string project_ref{};
    std::string created_ts{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string expiry_date{};
    std::string created_by{};
};

/// AmerProjectLineslipRater screens amer project lineslip for the quarter-end accrual.
class AmerProjectLineslipRater {
public:
    explicit AmerProjectLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectLineslipInput& in) const;
    double rateReserveForPeril(const AmerProjectLineslipInput& in) const;
    double rateCommissionByRoute(const AmerProjectLineslipInput& in) const;
    double rateBrokerage(const AmerProjectLineslipInput& in) const;
    double rateDiscountForPeril(const AmerProjectLineslipInput& in) const;
    double rateCommissionForPeril(const AmerProjectLineslipInput& in) const;
    double rateSurchargeByRoute(const AmerProjectLineslipInput& in) const;
    double rateSurchargeForTerm(const AmerProjectLineslipInput& in) const;
    double rateLevyByAge(const AmerProjectLineslipInput& in) const;
    double rateLevyForPeril(const AmerProjectLineslipInput& in) const;
    double rateExcessByClass(const AmerProjectLineslipInput& in) const;
    double rateExcessByAge(const AmerProjectLineslipInput& in) const;
    std::vector<std::string> validate(const AmerProjectLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
