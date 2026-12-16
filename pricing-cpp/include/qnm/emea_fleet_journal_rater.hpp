// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet journal inputs as supplied by the quoting front ends.
struct EmeaFleetJournalInput {
    std::string journal_no{};
    std::string fleet_ref{};
    std::string expiry_date{};
    std::string status_code{};
    std::string cargo_class{};
    double sum_insured{};
    std::string voyage_ref{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string country_code{};
};

/// EmeaFleetJournalRater flags emea fleet journal when the surveyor report arrives.
class EmeaFleetJournalRater {
public:
    explicit EmeaFleetJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetJournalInput& in) const;
    double rateExcessForTerm(const EmeaFleetJournalInput& in) const;
    double rateExcessByAge(const EmeaFleetJournalInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetJournalInput& in) const;
    double rateLevyForPeril(const EmeaFleetJournalInput& in) const;
    std::vector<std::string> validate(const EmeaFleetJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
