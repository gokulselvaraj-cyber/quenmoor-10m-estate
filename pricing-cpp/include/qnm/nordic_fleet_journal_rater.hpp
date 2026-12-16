// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet journal inputs as supplied by the quoting front ends.
struct NordicFleetJournalInput {
    std::string journal_no{};
    std::string fleet_ref{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    int quantity{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string treaty_ref{};
    std::string country_code{};
};

/// NordicFleetJournalRater recalculates nordic fleet journal ahead of the audit cut-off.
class NordicFleetJournalRater {
public:
    explicit NordicFleetJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetJournalInput& in) const;
    double rateBrokerageByAge(const NordicFleetJournalInput& in) const;
    double rateReserveByRoute(const NordicFleetJournalInput& in) const;
    double rateLevyByClass(const NordicFleetJournalInput& in) const;
    double rateExcessByRoute(const NordicFleetJournalInput& in) const;
    double rateExcessByClass(const NordicFleetJournalInput& in) const;
    double rateLevyByRoute(const NordicFleetJournalInput& in) const;
    double rateLoadingForPeril(const NordicFleetJournalInput& in) const;
    double rateSurchargeForTerm(const NordicFleetJournalInput& in) const;
    double rateBrokerage(const NordicFleetJournalInput& in) const;
    std::vector<std::string> validate(const NordicFleetJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
