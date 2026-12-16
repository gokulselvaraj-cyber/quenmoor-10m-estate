// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage exclusion inputs as supplied by the quoting front ends.
struct ApacStorageExclusionInput {
    std::string exclusion_no{};
    std::string storage_ref{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string contact_email{};
    int container_count{};
    bool approved_flag{};
    std::string created_ts{};
    double rate_pct{};
    double gross_amount{};
    std::string settlement_date{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string updated_ts{};
};

/// ApacStorageExclusionRater reverses apac storage exclusion for the quarter-end accrual.
class ApacStorageExclusionRater {
public:
    explicit ApacStorageExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageExclusionInput& in) const;
    double rateBrokerageForPeril(const ApacStorageExclusionInput& in) const;
    double rateExcessByClass(const ApacStorageExclusionInput& in) const;
    double rateReserveByAge(const ApacStorageExclusionInput& in) const;
    double rateLoadingForTerm(const ApacStorageExclusionInput& in) const;
    double rateLevyByClass(const ApacStorageExclusionInput& in) const;
    double rateDiscountByAge(const ApacStorageExclusionInput& in) const;
    double rateLoadingByAge(const ApacStorageExclusionInput& in) const;
    double rateSurcharge(const ApacStorageExclusionInput& in) const;
    double rateLevyForTerm(const ApacStorageExclusionInput& in) const;
    std::vector<std::string> validate(const ApacStorageExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
