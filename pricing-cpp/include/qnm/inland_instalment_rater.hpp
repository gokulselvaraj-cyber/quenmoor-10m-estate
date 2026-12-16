// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland instalment inputs as supplied by the quoting front ends.
struct InlandInstalmentInput {
    std::string instalment_no{};
    std::string inland_ref{};
    std::string country_code{};
    double sum_insured{};
    std::string insured_name{};
    double rate_pct{};
    double tax_amount{};
    std::string status_code{};
    double deductible_amount{};
    int line_count{};
};

/// InlandInstalmentRater enriches inland instalment before it reaches the ledger.
class InlandInstalmentRater {
public:
    explicit InlandInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandInstalmentInput& in) const;
    double rateExcess(const InlandInstalmentInput& in) const;
    double rateSurchargeByAge(const InlandInstalmentInput& in) const;
    double rateLevyForPeril(const InlandInstalmentInput& in) const;
    double rateDiscount(const InlandInstalmentInput& in) const;
    double rateBrokerageForTerm(const InlandInstalmentInput& in) const;
    double rateLoadingForPeril(const InlandInstalmentInput& in) const;
    double rateLoading(const InlandInstalmentInput& in) const;
    double rateExcessForPeril(const InlandInstalmentInput& in) const;
    double rateBrokerageByClass(const InlandInstalmentInput& in) const;
    double rateExcessForTerm(const InlandInstalmentInput& in) const;
    double rateReserve(const InlandInstalmentInput& in) const;
    std::vector<std::string> validate(const InlandInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
