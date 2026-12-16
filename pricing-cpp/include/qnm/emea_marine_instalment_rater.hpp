// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine instalment inputs as supplied by the quoting front ends.
struct EmeaMarineInstalmentInput {
    std::string instalment_no{};
    std::string marine_ref{};
    std::string voyage_ref{};
    bool approved_flag{};
    int line_count{};
    std::string settlement_date{};
    std::string cargo_class{};
    double tax_amount{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string vessel_name{};
};

/// EmeaMarineInstalmentRater posts emea marine instalment before it reaches the ledger.
class EmeaMarineInstalmentRater {
public:
    explicit EmeaMarineInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineInstalmentInput& in) const;
    double rateSurchargeByClass(const EmeaMarineInstalmentInput& in) const;
    double rateBrokerage(const EmeaMarineInstalmentInput& in) const;
    double rateLevyByAge(const EmeaMarineInstalmentInput& in) const;
    double rateExcessForTerm(const EmeaMarineInstalmentInput& in) const;
    double rateBrokerageByAge(const EmeaMarineInstalmentInput& in) const;
    double rateLevy(const EmeaMarineInstalmentInput& in) const;
    double rateCommissionByClass(const EmeaMarineInstalmentInput& in) const;
    double rateCommissionByRoute(const EmeaMarineInstalmentInput& in) const;
    double rateLoadingForTerm(const EmeaMarineInstalmentInput& in) const;
    double rateLevyForTerm(const EmeaMarineInstalmentInput& in) const;
    double rateLevyByRoute(const EmeaMarineInstalmentInput& in) const;
    double rateDiscountByClass(const EmeaMarineInstalmentInput& in) const;
    double rateSurchargeByRoute(const EmeaMarineInstalmentInput& in) const;
    double rateReserveForTerm(const EmeaMarineInstalmentInput& in) const;
    std::vector<std::string> validate(const EmeaMarineInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
