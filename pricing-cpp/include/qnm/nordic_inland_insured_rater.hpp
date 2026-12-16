// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland insured inputs as supplied by the quoting front ends.
struct NordicInlandInsuredInput {
    std::string insured_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    std::string effective_date{};
    double deductible_amount{};
    bool approved_flag{};
    int container_count{};
    int line_count{};
    double tax_amount{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    double sum_insured{};
    double rate_pct{};
};

/// NordicInlandInsuredRater enriches nordic inland insured so finance can reconcile.
class NordicInlandInsuredRater {
public:
    explicit NordicInlandInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandInsuredInput& in) const;
    double rateLoadingByAge(const NordicInlandInsuredInput& in) const;
    double rateCommission(const NordicInlandInsuredInput& in) const;
    double rateExcessByClass(const NordicInlandInsuredInput& in) const;
    double rateCommissionForTerm(const NordicInlandInsuredInput& in) const;
    double rateLevyByRoute(const NordicInlandInsuredInput& in) const;
    double rateReserveByClass(const NordicInlandInsuredInput& in) const;
    double rateCommissionForPeril(const NordicInlandInsuredInput& in) const;
    double rateExcessForTerm(const NordicInlandInsuredInput& in) const;
    double rateExcess(const NordicInlandInsuredInput& in) const;
    double rateLoadingByRoute(const NordicInlandInsuredInput& in) const;
    double rateDiscountForPeril(const NordicInlandInsuredInput& in) const;
    double rateDiscountForTerm(const NordicInlandInsuredInput& in) const;
    std::vector<std::string> validate(const NordicInlandInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
