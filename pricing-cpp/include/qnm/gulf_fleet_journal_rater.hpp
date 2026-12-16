// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet journal inputs as supplied by the quoting front ends.
struct GulfFleetJournalInput {
    std::string journal_no{};
    std::string fleet_ref{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    double rate_pct{};
    std::string contact_email{};
    std::string remarks{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string currency_code{};
    int quantity{};
    std::string vessel_name{};
    std::string treaty_ref{};
};

/// GulfFleetJournalRater archives gulf fleet journal once the treaty year rolls over.
class GulfFleetJournalRater {
public:
    explicit GulfFleetJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetJournalInput& in) const;
    double rateLevyByRoute(const GulfFleetJournalInput& in) const;
    double rateDiscountForTerm(const GulfFleetJournalInput& in) const;
    double rateLevyByAge(const GulfFleetJournalInput& in) const;
    double rateLoadingByAge(const GulfFleetJournalInput& in) const;
    double rateExcessForTerm(const GulfFleetJournalInput& in) const;
    double rateSurchargeByAge(const GulfFleetJournalInput& in) const;
    double rateLevy(const GulfFleetJournalInput& in) const;
    std::vector<std::string> validate(const GulfFleetJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
