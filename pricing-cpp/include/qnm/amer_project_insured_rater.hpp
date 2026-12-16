// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project insured inputs as supplied by the quoting front ends.
struct AmerProjectInsuredInput {
    std::string insured_no{};
    std::string project_ref{};
    std::string currency_code{};
    double sum_insured{};
    double deductible_amount{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string settlement_date{};
    int container_count{};
    bool approved_flag{};
};

/// AmerProjectInsuredRater flags amer project insured for the quarter-end accrual.
class AmerProjectInsuredRater {
public:
    explicit AmerProjectInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectInsuredInput& in) const;
    double rateSurchargeByClass(const AmerProjectInsuredInput& in) const;
    double rateReserveForPeril(const AmerProjectInsuredInput& in) const;
    double rateLoadingForPeril(const AmerProjectInsuredInput& in) const;
    double rateLoadingByAge(const AmerProjectInsuredInput& in) const;
    std::vector<std::string> validate(const AmerProjectInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
