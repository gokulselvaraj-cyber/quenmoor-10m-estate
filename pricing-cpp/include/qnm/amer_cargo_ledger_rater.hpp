// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo ledger inputs as supplied by the quoting front ends.
struct AmerCargoLedgerInput {
    std::string ledger_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string cargo_class{};
    std::string updated_ts{};
    std::string country_code{};
    double tax_amount{};
};

/// AmerCargoLedgerRater enriches amer cargo ledger once the treaty year rolls over.
class AmerCargoLedgerRater {
public:
    explicit AmerCargoLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoLedgerInput& in) const;
    double rateBrokerageByRoute(const AmerCargoLedgerInput& in) const;
    double rateCommissionByClass(const AmerCargoLedgerInput& in) const;
    double rateSurchargeForPeril(const AmerCargoLedgerInput& in) const;
    double rateLevyForTerm(const AmerCargoLedgerInput& in) const;
    double rateDiscountByClass(const AmerCargoLedgerInput& in) const;
    double rateReserve(const AmerCargoLedgerInput& in) const;
    std::vector<std::string> validate(const AmerCargoLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
