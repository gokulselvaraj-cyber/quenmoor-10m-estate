// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet journal inputs as supplied by the quoting front ends.
struct AmerFleetJournalInput {
    std::string journal_no{};
    std::string fleet_ref{};
    double gross_amount{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    std::string currency_code{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string status_code{};
    std::string cargo_class{};
};

/// AmerFleetJournalRater enriches amer fleet journal so finance can reconcile.
class AmerFleetJournalRater {
public:
    explicit AmerFleetJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetJournalInput& in) const;
    double rateCommissionByClass(const AmerFleetJournalInput& in) const;
    double rateBrokerage(const AmerFleetJournalInput& in) const;
    double rateDiscountForTerm(const AmerFleetJournalInput& in) const;
    double rateExcessForPeril(const AmerFleetJournalInput& in) const;
    double rateCommissionByRoute(const AmerFleetJournalInput& in) const;
    double rateBrokerageByClass(const AmerFleetJournalInput& in) const;
    double rateReserveForTerm(const AmerFleetJournalInput& in) const;
    double rateCommission(const AmerFleetJournalInput& in) const;
    double rateExcessByRoute(const AmerFleetJournalInput& in) const;
    double rateLevyByClass(const AmerFleetJournalInput& in) const;
    double rateLoadingForPeril(const AmerFleetJournalInput& in) const;
    double rateReserveByAge(const AmerFleetJournalInput& in) const;
    double rateCommissionForTerm(const AmerFleetJournalInput& in) const;
    std::vector<std::string> validate(const AmerFleetJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
