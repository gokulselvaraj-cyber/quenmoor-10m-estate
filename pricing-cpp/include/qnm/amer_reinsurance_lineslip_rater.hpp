// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance lineslip inputs as supplied by the quoting front ends.
struct AmerReinsuranceLineslipInput {
    std::string lineslip_no{};
    std::string reinsurance_ref{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    double net_amount{};
    double gross_amount{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string effective_date{};
};

/// AmerReinsuranceLineslipRater flags amer reinsurance lineslip before it reaches the ledger.
class AmerReinsuranceLineslipRater {
public:
    explicit AmerReinsuranceLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceLineslipInput& in) const;
    double rateCommissionForPeril(const AmerReinsuranceLineslipInput& in) const;
    double rateDiscount(const AmerReinsuranceLineslipInput& in) const;
    double rateDiscountByClass(const AmerReinsuranceLineslipInput& in) const;
    double rateLevyForPeril(const AmerReinsuranceLineslipInput& in) const;
    double rateLevyForTerm(const AmerReinsuranceLineslipInput& in) const;
    double rateReserveByAge(const AmerReinsuranceLineslipInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
