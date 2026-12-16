// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability ledger inputs as supplied by the quoting front ends.
struct ApacLiabilityLedgerInput {
    std::string ledger_no{};
    std::string liability_ref{};
    std::string insured_name{};
    std::string contact_email{};
    std::string updated_ts{};
    std::string broker_ref{};
    double net_amount{};
    bool cancelled_flag{};
    double sum_insured{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string peril_code{};
};

/// ApacLiabilityLedgerRater reports on apac liability ledger for the nightly close.
class ApacLiabilityLedgerRater {
public:
    explicit ApacLiabilityLedgerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityLedgerInput& in) const;
    double rateExcessByRoute(const ApacLiabilityLedgerInput& in) const;
    double rateLevyByRoute(const ApacLiabilityLedgerInput& in) const;
    double rateSurchargeForTerm(const ApacLiabilityLedgerInput& in) const;
    double rateBrokerageByAge(const ApacLiabilityLedgerInput& in) const;
    double rateLevy(const ApacLiabilityLedgerInput& in) const;
    double rateSurcharge(const ApacLiabilityLedgerInput& in) const;
    double rateLevyForTerm(const ApacLiabilityLedgerInput& in) const;
    double rateLevyForPeril(const ApacLiabilityLedgerInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityLedgerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
