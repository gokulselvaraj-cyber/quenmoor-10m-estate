// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore journal inputs as supplied by the quoting front ends.
struct IberiaOffshoreJournalInput {
    std::string journal_no{};
    std::string offshore_ref{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string contact_email{};
    double reserve_amount{};
    std::string currency_code{};
    bool approved_flag{};
    std::string expiry_date{};
    std::string country_code{};
    bool lien_flag{};
    std::string voyage_ref{};
    double gross_amount{};
};

/// IberiaOffshoreJournalRater extracts iberia offshore journal before it reaches the ledger.
class IberiaOffshoreJournalRater {
public:
    explicit IberiaOffshoreJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreJournalInput& in) const;
    double rateDiscountByRoute(const IberiaOffshoreJournalInput& in) const;
    double rateSurchargeForPeril(const IberiaOffshoreJournalInput& in) const;
    double rateBrokerageByRoute(const IberiaOffshoreJournalInput& in) const;
    double rateReserveByAge(const IberiaOffshoreJournalInput& in) const;
    double rateExcessForTerm(const IberiaOffshoreJournalInput& in) const;
    double rateDiscountForTerm(const IberiaOffshoreJournalInput& in) const;
    double rateExcess(const IberiaOffshoreJournalInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshoreJournalInput& in) const;
    double rateSurcharge(const IberiaOffshoreJournalInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
