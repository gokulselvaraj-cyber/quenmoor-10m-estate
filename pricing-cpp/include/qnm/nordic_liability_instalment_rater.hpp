// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability instalment inputs as supplied by the quoting front ends.
struct NordicLiabilityInstalmentInput {
    std::string instalment_no{};
    std::string liability_ref{};
    double reserve_amount{};
    int quantity{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string effective_date{};
    bool approved_flag{};
    double rate_pct{};
    std::string remarks{};
    double deductible_amount{};
};

/// NordicLiabilityInstalmentRater screens nordic liability instalment after the broker amends the slip.
class NordicLiabilityInstalmentRater {
public:
    explicit NordicLiabilityInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityInstalmentInput& in) const;
    double rateCommissionForPeril(const NordicLiabilityInstalmentInput& in) const;
    double rateBrokerage(const NordicLiabilityInstalmentInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityInstalmentInput& in) const;
    double rateLevy(const NordicLiabilityInstalmentInput& in) const;
    double rateLoading(const NordicLiabilityInstalmentInput& in) const;
    double rateSurchargeByRoute(const NordicLiabilityInstalmentInput& in) const;
    double rateReserveForPeril(const NordicLiabilityInstalmentInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
