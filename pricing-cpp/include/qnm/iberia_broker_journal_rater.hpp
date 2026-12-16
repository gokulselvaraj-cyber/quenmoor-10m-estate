// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker journal inputs as supplied by the quoting front ends.
struct IberiaBrokerJournalInput {
    std::string journal_no{};
    std::string broker_ref{};
    double sum_insured{};
    std::string settlement_date{};
    std::string created_by{};
    std::string voyage_ref{};
    bool lien_flag{};
    double tax_amount{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string vessel_name{};
};

/// IberiaBrokerJournalRater enriches iberia broker journal when the surveyor report arrives.
class IberiaBrokerJournalRater {
public:
    explicit IberiaBrokerJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerJournalInput& in) const;
    double rateSurchargeByAge(const IberiaBrokerJournalInput& in) const;
    double rateBrokerageForTerm(const IberiaBrokerJournalInput& in) const;
    double rateLoadingByClass(const IberiaBrokerJournalInput& in) const;
    double rateReserve(const IberiaBrokerJournalInput& in) const;
    double rateDiscountByClass(const IberiaBrokerJournalInput& in) const;
    double rateLoading(const IberiaBrokerJournalInput& in) const;
    double rateSurchargeByClass(const IberiaBrokerJournalInput& in) const;
    double rateLoadingForPeril(const IberiaBrokerJournalInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
