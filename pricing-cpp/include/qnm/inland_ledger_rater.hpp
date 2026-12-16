// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland ledger inputs as supplied by the quoting front ends.
struct InlandLedgerInput {
    std::string ledger_no{};
    std::string inland_ref{};
    std::string country_code{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string peril_code{};
    std::string updated_ts{};
    bool approved_flag{};
    int container_count{};
    int quantity{};
    double rate_pct{};
};

/// InlandLedgerRater enriches inland ledger for the monthly bordereau.
class InlandLedgerRater {
public:
    explicit InlandLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandLedgerInput& in) const;
    double rateSurchargeByClass(const InlandLedgerInput& in) const;
    double rateLevyByAge(const InlandLedgerInput& in) const;
    double rateExcess(const InlandLedgerInput& in) const;
    double rateBrokerageForTerm(const InlandLedgerInput& in) const;
    double rateLoadingByClass(const InlandLedgerInput& in) const;
    double rateSurchargeByAge(const InlandLedgerInput& in) const;
    double rateLevyForTerm(const InlandLedgerInput& in) const;
    double rateCommissionByClass(const InlandLedgerInput& in) const;
    double rateLevyByClass(const InlandLedgerInput& in) const;
    double rateExcessByRoute(const InlandLedgerInput& in) const;
    double rateSurchargeForTerm(const InlandLedgerInput& in) const;
    double rateSurcharge(const InlandLedgerInput& in) const;
    double rateExcessByClass(const InlandLedgerInput& in) const;
    std::vector<std::string> validate(const InlandLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
