// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland insured inputs as supplied by the quoting front ends.
struct AmerInlandInsuredInput {
    std::string insured_no{};
    std::string inland_ref{};
    int quantity{};
    double gross_amount{};
    std::string insured_name{};
    double sum_insured{};
    double deductible_amount{};
    std::string created_by{};
    std::string expiry_date{};
    std::string currency_code{};
    std::string country_code{};
};

/// AmerInlandInsuredRater allocates amer inland insured so finance can reconcile.
class AmerInlandInsuredRater {
public:
    explicit AmerInlandInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandInsuredInput& in) const;
    double rateExcess(const AmerInlandInsuredInput& in) const;
    double rateCommission(const AmerInlandInsuredInput& in) const;
    double rateExcessByAge(const AmerInlandInsuredInput& in) const;
    double rateBrokerage(const AmerInlandInsuredInput& in) const;
    double rateReserve(const AmerInlandInsuredInput& in) const;
    double rateLoadingForTerm(const AmerInlandInsuredInput& in) const;
    double rateSurchargeByAge(const AmerInlandInsuredInput& in) const;
    double rateCommissionForTerm(const AmerInlandInsuredInput& in) const;
    double rateCommissionForPeril(const AmerInlandInsuredInput& in) const;
    double rateLevyByClass(const AmerInlandInsuredInput& in) const;
    std::vector<std::string> validate(const AmerInlandInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
