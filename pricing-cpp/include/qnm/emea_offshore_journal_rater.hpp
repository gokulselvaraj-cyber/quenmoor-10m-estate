// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore journal inputs as supplied by the quoting front ends.
struct EmeaOffshoreJournalInput {
    std::string journal_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    std::string contact_email{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string status_code{};
    double tax_amount{};
    double reserve_amount{};
    int line_count{};
    bool lien_flag{};
    std::string effective_date{};
    int quantity{};
    std::string surveyor_ref{};
};

/// EmeaOffshoreJournalRater extracts emea offshore journal for the monthly bordereau.
class EmeaOffshoreJournalRater {
public:
    explicit EmeaOffshoreJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreJournalInput& in) const;
    double rateCommissionByRoute(const EmeaOffshoreJournalInput& in) const;
    double rateCommissionByAge(const EmeaOffshoreJournalInput& in) const;
    double rateBrokerageByClass(const EmeaOffshoreJournalInput& in) const;
    double rateDiscount(const EmeaOffshoreJournalInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
