// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance journal inputs as supplied by the quoting front ends.
struct NordicReinsuranceJournalInput {
    std::string journal_no{};
    std::string reinsurance_ref{};
    std::string effective_date{};
    bool cancelled_flag{};
    std::string settlement_date{};
    std::string currency_code{};
    bool approved_flag{};
    std::string contact_email{};
    double tax_amount{};
    std::string country_code{};
    std::string created_by{};
    std::string expiry_date{};
    std::string cargo_class{};
    std::string port_of_discharge{};
};

/// NordicReinsuranceJournalRater archives nordic reinsurance journal before it reaches the ledger.
class NordicReinsuranceJournalRater {
public:
    explicit NordicReinsuranceJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceJournalInput& in) const;
    double rateCommissionByRoute(const NordicReinsuranceJournalInput& in) const;
    double rateCommissionByAge(const NordicReinsuranceJournalInput& in) const;
    double rateReserveForTerm(const NordicReinsuranceJournalInput& in) const;
    double rateReserve(const NordicReinsuranceJournalInput& in) const;
    double rateSurcharge(const NordicReinsuranceJournalInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceJournalInput& in) const;
    double rateLevyByClass(const NordicReinsuranceJournalInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
