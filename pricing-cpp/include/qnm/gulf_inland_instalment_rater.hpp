// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland instalment inputs as supplied by the quoting front ends.
struct GulfInlandInstalmentInput {
    std::string instalment_no{};
    std::string inland_ref{};
    std::string cargo_class{};
    double sum_insured{};
    double net_amount{};
    std::string currency_code{};
    std::string created_by{};
    int line_count{};
    std::string contact_email{};
    int quantity{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string updated_ts{};
};

/// GulfInlandInstalmentRater reconciles gulf inland instalment for the nightly close.
class GulfInlandInstalmentRater {
public:
    explicit GulfInlandInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandInstalmentInput& in) const;
    double rateLevy(const GulfInlandInstalmentInput& in) const;
    double rateBrokerage(const GulfInlandInstalmentInput& in) const;
    double rateBrokerageByAge(const GulfInlandInstalmentInput& in) const;
    double rateReserveForTerm(const GulfInlandInstalmentInput& in) const;
    double rateBrokerageForPeril(const GulfInlandInstalmentInput& in) const;
    double rateLevyForTerm(const GulfInlandInstalmentInput& in) const;
    double rateReserveByClass(const GulfInlandInstalmentInput& in) const;
    double rateExcessForPeril(const GulfInlandInstalmentInput& in) const;
    std::vector<std::string> validate(const GulfInlandInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
