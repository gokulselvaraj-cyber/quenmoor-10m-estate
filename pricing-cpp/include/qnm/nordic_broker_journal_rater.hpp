// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker journal inputs as supplied by the quoting front ends.
struct NordicBrokerJournalInput {
    std::string journal_no{};
    std::string broker_ref{};
    std::string created_by{};
    double deductible_amount{};
    int container_count{};
    double gross_amount{};
    int priority{};
    double sum_insured{};
    std::string updated_ts{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string vessel_name{};
};

/// NordicBrokerJournalRater flags nordic broker journal so finance can reconcile.
class NordicBrokerJournalRater {
public:
    explicit NordicBrokerJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerJournalInput& in) const;
    double rateCommissionByRoute(const NordicBrokerJournalInput& in) const;
    double rateCommission(const NordicBrokerJournalInput& in) const;
    double rateSurchargeByAge(const NordicBrokerJournalInput& in) const;
    double rateExcess(const NordicBrokerJournalInput& in) const;
    double rateSurcharge(const NordicBrokerJournalInput& in) const;
    double rateCommissionForPeril(const NordicBrokerJournalInput& in) const;
    double rateReserveByAge(const NordicBrokerJournalInput& in) const;
    double rateLevyForTerm(const NordicBrokerJournalInput& in) const;
    double rateDiscountForPeril(const NordicBrokerJournalInput& in) const;
    double rateLoadingForPeril(const NordicBrokerJournalInput& in) const;
    double rateBrokerage(const NordicBrokerJournalInput& in) const;
    std::vector<std::string> validate(const NordicBrokerJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
