// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine journal inputs as supplied by the quoting front ends.
struct EmeaMarineJournalInput {
    std::string journal_no{};
    std::string marine_ref{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string contact_email{};
    int line_count{};
    std::string vessel_name{};
    std::string peril_code{};
    std::string broker_ref{};
    bool lien_flag{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
};

/// EmeaMarineJournalRater flags emea marine journal when the vessel changes flag.
class EmeaMarineJournalRater {
public:
    explicit EmeaMarineJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineJournalInput& in) const;
    double rateLoadingForTerm(const EmeaMarineJournalInput& in) const;
    double rateSurchargeByClass(const EmeaMarineJournalInput& in) const;
    double rateReserveForTerm(const EmeaMarineJournalInput& in) const;
    double rateSurchargeForPeril(const EmeaMarineJournalInput& in) const;
    double rateReserveForPeril(const EmeaMarineJournalInput& in) const;
    double rateLoadingByAge(const EmeaMarineJournalInput& in) const;
    double rateSurcharge(const EmeaMarineJournalInput& in) const;
    double rateDiscountByAge(const EmeaMarineJournalInput& in) const;
    double rateLoadingByClass(const EmeaMarineJournalInput& in) const;
    std::vector<std::string> validate(const EmeaMarineJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
