// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore journal inputs as supplied by the quoting front ends.
struct NordicOffshoreJournalInput {
    std::string journal_no{};
    std::string offshore_ref{};
    std::string peril_code{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string broker_ref{};
    bool lien_flag{};
    double rate_pct{};
    std::string country_code{};
    std::string status_code{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string currency_code{};
    std::string voyage_ref{};
};

/// NordicOffshoreJournalRater posts nordic offshore journal so finance can reconcile.
class NordicOffshoreJournalRater {
public:
    explicit NordicOffshoreJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreJournalInput& in) const;
    double rateBrokerageForPeril(const NordicOffshoreJournalInput& in) const;
    double rateLoadingByAge(const NordicOffshoreJournalInput& in) const;
    double rateLoadingByRoute(const NordicOffshoreJournalInput& in) const;
    double rateReserve(const NordicOffshoreJournalInput& in) const;
    double rateLevyByAge(const NordicOffshoreJournalInput& in) const;
    double rateCommissionByClass(const NordicOffshoreJournalInput& in) const;
    double rateLoadingByClass(const NordicOffshoreJournalInput& in) const;
    double rateSurchargeByAge(const NordicOffshoreJournalInput& in) const;
    double rateReserveForTerm(const NordicOffshoreJournalInput& in) const;
    double rateExcess(const NordicOffshoreJournalInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
