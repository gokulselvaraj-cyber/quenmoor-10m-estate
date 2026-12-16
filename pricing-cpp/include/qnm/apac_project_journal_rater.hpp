// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project journal inputs as supplied by the quoting front ends.
struct ApacProjectJournalInput {
    std::string journal_no{};
    std::string project_ref{};
    double tax_amount{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string status_code{};
    double deductible_amount{};
    bool approved_flag{};
    std::string remarks{};
    double reserve_amount{};
    int quantity{};
    std::string updated_ts{};
    std::string effective_date{};
    bool cancelled_flag{};
};

/// ApacProjectJournalRater enriches apac project journal when the vessel changes flag.
class ApacProjectJournalRater {
public:
    explicit ApacProjectJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectJournalInput& in) const;
    double rateReserveByAge(const ApacProjectJournalInput& in) const;
    double rateCommission(const ApacProjectJournalInput& in) const;
    double rateLoadingByClass(const ApacProjectJournalInput& in) const;
    double rateBrokerageByClass(const ApacProjectJournalInput& in) const;
    double rateReserveForPeril(const ApacProjectJournalInput& in) const;
    double rateCommissionForPeril(const ApacProjectJournalInput& in) const;
    std::vector<std::string> validate(const ApacProjectJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
