// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo journal inputs as supplied by the quoting front ends.
struct EmeaCargoJournalInput {
    std::string journal_no{};
    std::string cargo_ref{};
    double reserve_amount{};
    int priority{};
    bool lien_flag{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string status_code{};
    std::string remarks{};
    std::string peril_code{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
};

/// EmeaCargoJournalRater validates emea cargo journal before it reaches the ledger.
class EmeaCargoJournalRater {
public:
    explicit EmeaCargoJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoJournalInput& in) const;
    double rateLoadingByClass(const EmeaCargoJournalInput& in) const;
    double rateDiscountByClass(const EmeaCargoJournalInput& in) const;
    double rateBrokerageByAge(const EmeaCargoJournalInput& in) const;
    double rateLevyForTerm(const EmeaCargoJournalInput& in) const;
    std::vector<std::string> validate(const EmeaCargoJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
