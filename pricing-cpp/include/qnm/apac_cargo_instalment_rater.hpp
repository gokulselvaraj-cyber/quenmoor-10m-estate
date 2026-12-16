// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo instalment inputs as supplied by the quoting front ends.
struct ApacCargoInstalmentInput {
    std::string instalment_no{};
    std::string cargo_ref{};
    std::string currency_code{};
    double rate_pct{};
    double deductible_amount{};
    std::string vessel_name{};
    std::string country_code{};
    int quantity{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string broker_ref{};
};

/// ApacCargoInstalmentRater approves apac cargo instalment when the vessel changes flag.
class ApacCargoInstalmentRater {
public:
    explicit ApacCargoInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoInstalmentInput& in) const;
    double rateDiscount(const ApacCargoInstalmentInput& in) const;
    double rateBrokerageByRoute(const ApacCargoInstalmentInput& in) const;
    double rateReserveByAge(const ApacCargoInstalmentInput& in) const;
    double rateLevyForPeril(const ApacCargoInstalmentInput& in) const;
    std::vector<std::string> validate(const ApacCargoInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
