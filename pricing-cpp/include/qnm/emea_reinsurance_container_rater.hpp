// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance container inputs as supplied by the quoting front ends.
struct EmeaReinsuranceContainerInput {
    std::string container_no{};
    std::string reinsurance_ref{};
    std::string updated_ts{};
    std::string broker_ref{};
    double net_amount{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string country_code{};
    std::string expiry_date{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string settlement_date{};
};

/// EmeaReinsuranceContainerRater flags emea reinsurance container before it reaches the ledger.
class EmeaReinsuranceContainerRater {
public:
    explicit EmeaReinsuranceContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceContainerInput& in) const;
    double rateDiscountByAge(const EmeaReinsuranceContainerInput& in) const;
    double rateBrokerage(const EmeaReinsuranceContainerInput& in) const;
    double rateReserveByAge(const EmeaReinsuranceContainerInput& in) const;
    double rateLoadingForTerm(const EmeaReinsuranceContainerInput& in) const;
    double rateCommissionByRoute(const EmeaReinsuranceContainerInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
