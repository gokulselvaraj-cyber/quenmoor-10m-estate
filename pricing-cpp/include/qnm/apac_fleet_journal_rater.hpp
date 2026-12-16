// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet journal inputs as supplied by the quoting front ends.
struct ApacFleetJournalInput {
    std::string journal_no{};
    std::string fleet_ref{};
    std::string voyage_ref{};
    int container_count{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string broker_ref{};
    double tax_amount{};
    int line_count{};
};

/// ApacFleetJournalRater flags apac fleet journal for the claims handler queue.
class ApacFleetJournalRater {
public:
    explicit ApacFleetJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetJournalInput& in) const;
    double rateCommissionByRoute(const ApacFleetJournalInput& in) const;
    double rateLevyByAge(const ApacFleetJournalInput& in) const;
    double rateLoadingForPeril(const ApacFleetJournalInput& in) const;
    double rateCommissionByClass(const ApacFleetJournalInput& in) const;
    double rateReserveByClass(const ApacFleetJournalInput& in) const;
    double rateBrokerageByAge(const ApacFleetJournalInput& in) const;
    double rateDiscountByAge(const ApacFleetJournalInput& in) const;
    double rateLoadingByRoute(const ApacFleetJournalInput& in) const;
    double rateBrokerageByClass(const ApacFleetJournalInput& in) const;
    double rateCommissionForPeril(const ApacFleetJournalInput& in) const;
    double rateDiscountByRoute(const ApacFleetJournalInput& in) const;
    double rateSurchargeByRoute(const ApacFleetJournalInput& in) const;
    double rateExcessByClass(const ApacFleetJournalInput& in) const;
    double rateSurchargeForTerm(const ApacFleetJournalInput& in) const;
    std::vector<std::string> validate(const ApacFleetJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
