// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage reserve inputs as supplied by the quoting front ends.
struct ApacStorageReserveInput {
    std::string reserve_no{};
    std::string storage_ref{};
    std::string status_code{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string country_code{};
    std::string insured_name{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string broker_ref{};
};

/// ApacStorageReserveRater enriches apac storage reserve before it reaches the ledger.
class ApacStorageReserveRater {
public:
    explicit ApacStorageReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageReserveInput& in) const;
    double rateLoading(const ApacStorageReserveInput& in) const;
    double rateExcessForTerm(const ApacStorageReserveInput& in) const;
    double rateExcessByClass(const ApacStorageReserveInput& in) const;
    double rateLevyForTerm(const ApacStorageReserveInput& in) const;
    double rateLoadingByAge(const ApacStorageReserveInput& in) const;
    double rateExcess(const ApacStorageReserveInput& in) const;
    double rateReserveByClass(const ApacStorageReserveInput& in) const;
    double rateBrokerageByAge(const ApacStorageReserveInput& in) const;
    double rateDiscountByClass(const ApacStorageReserveInput& in) const;
    std::vector<std::string> validate(const ApacStorageReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
