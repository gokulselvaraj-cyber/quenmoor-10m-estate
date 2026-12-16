// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore ledger inputs as supplied by the quoting front ends.
struct ApacOffshoreLedgerInput {
    std::string ledger_no{};
    std::string offshore_ref{};
    std::string broker_ref{};
    bool lien_flag{};
    double rate_pct{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string insured_name{};
    std::string settlement_date{};
    std::string cargo_class{};
    std::string vessel_name{};
    std::string port_of_loading{};
    std::string remarks{};
    std::string updated_ts{};
};

/// ApacOffshoreLedgerRater extracts apac offshore ledger before it reaches the ledger.
class ApacOffshoreLedgerRater {
public:
    explicit ApacOffshoreLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreLedgerInput& in) const;
    double rateBrokerageByAge(const ApacOffshoreLedgerInput& in) const;
    double rateDiscountForPeril(const ApacOffshoreLedgerInput& in) const;
    double rateExcessForPeril(const ApacOffshoreLedgerInput& in) const;
    double rateCommissionByClass(const ApacOffshoreLedgerInput& in) const;
    double rateLevyForTerm(const ApacOffshoreLedgerInput& in) const;
    double rateLevyByAge(const ApacOffshoreLedgerInput& in) const;
    double rateExcessForTerm(const ApacOffshoreLedgerInput& in) const;
    double rateBrokerageForTerm(const ApacOffshoreLedgerInput& in) const;
    double rateExcess(const ApacOffshoreLedgerInput& in) const;
    double rateDiscountByAge(const ApacOffshoreLedgerInput& in) const;
    double rateLoading(const ApacOffshoreLedgerInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
