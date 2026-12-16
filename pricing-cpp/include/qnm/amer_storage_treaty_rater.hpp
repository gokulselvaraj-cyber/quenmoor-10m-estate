// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage treaty inputs as supplied by the quoting front ends.
struct AmerStorageTreatyInput {
    std::string treaty_no{};
    std::string storage_ref{};
    int line_count{};
    std::string created_ts{};
    int quantity{};
    bool lien_flag{};
    std::string insured_name{};
    std::string voyage_ref{};
    double deductible_amount{};
    double tax_amount{};
    bool approved_flag{};
    int priority{};
    double rate_pct{};
    std::string port_of_loading{};
};

/// AmerStorageTreatyRater reconciles amer storage treaty for the quarter-end accrual.
class AmerStorageTreatyRater {
public:
    explicit AmerStorageTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageTreatyInput& in) const;
    double rateLoadingByAge(const AmerStorageTreatyInput& in) const;
    double rateSurchargeForTerm(const AmerStorageTreatyInput& in) const;
    double rateCommissionByClass(const AmerStorageTreatyInput& in) const;
    double rateExcess(const AmerStorageTreatyInput& in) const;
    double rateLoadingByRoute(const AmerStorageTreatyInput& in) const;
    double rateLevyForPeril(const AmerStorageTreatyInput& in) const;
    std::vector<std::string> validate(const AmerStorageTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
