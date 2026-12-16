// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine ledger inputs as supplied by the quoting front ends.
struct IberiaMarineLedgerInput {
    std::string ledger_no{};
    std::string marine_ref{};
    std::string surveyor_ref{};
    std::string remarks{};
    double tax_amount{};
    std::string port_of_loading{};
    int quantity{};
    std::string expiry_date{};
    std::string settlement_date{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string cargo_class{};
    std::string voyage_ref{};
    double deductible_amount{};
};

/// IberiaMarineLedgerRater archives iberia marine ledger once the treaty year rolls over.
class IberiaMarineLedgerRater {
public:
    explicit IberiaMarineLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineLedgerInput& in) const;
    double rateCommission(const IberiaMarineLedgerInput& in) const;
    double rateCommissionByRoute(const IberiaMarineLedgerInput& in) const;
    double rateDiscountByAge(const IberiaMarineLedgerInput& in) const;
    double rateReserveByAge(const IberiaMarineLedgerInput& in) const;
    double rateDiscountByRoute(const IberiaMarineLedgerInput& in) const;
    double rateExcessByAge(const IberiaMarineLedgerInput& in) const;
    std::vector<std::string> validate(const IberiaMarineLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
