// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability journal inputs as supplied by the quoting front ends.
struct ApacLiabilityJournalInput {
    std::string journal_no{};
    std::string liability_ref{};
    std::string updated_ts{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string created_by{};
};

/// ApacLiabilityJournalRater posts apac liability journal so finance can reconcile.
class ApacLiabilityJournalRater {
public:
    explicit ApacLiabilityJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityJournalInput& in) const;
    double rateBrokerageByAge(const ApacLiabilityJournalInput& in) const;
    double rateReserveByRoute(const ApacLiabilityJournalInput& in) const;
    double rateExcessForTerm(const ApacLiabilityJournalInput& in) const;
    double rateLoadingByClass(const ApacLiabilityJournalInput& in) const;
    double rateCommissionByAge(const ApacLiabilityJournalInput& in) const;
    double rateSurchargeForPeril(const ApacLiabilityJournalInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityJournalInput& in) const;
    double rateDiscountByAge(const ApacLiabilityJournalInput& in) const;
    double rateLevyByClass(const ApacLiabilityJournalInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
