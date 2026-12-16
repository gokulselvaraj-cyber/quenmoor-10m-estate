// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project journal inputs as supplied by the quoting front ends.
struct NordicProjectJournalInput {
    std::string journal_no{};
    std::string project_ref{};
    std::string peril_code{};
    std::string created_ts{};
    std::string effective_date{};
    std::string port_of_loading{};
    double gross_amount{};
    double reserve_amount{};
    double sum_insured{};
    double gross_weight_kg{};
    bool lien_flag{};
    double tax_amount{};
    int container_count{};
    std::string expiry_date{};
};

/// NordicProjectJournalRater validates nordic project journal before it reaches the ledger.
class NordicProjectJournalRater {
public:
    explicit NordicProjectJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectJournalInput& in) const;
    double rateExcessByAge(const NordicProjectJournalInput& in) const;
    double rateExcessByRoute(const NordicProjectJournalInput& in) const;
    double rateLoadingForPeril(const NordicProjectJournalInput& in) const;
    double rateBrokerageByAge(const NordicProjectJournalInput& in) const;
    double rateLoadingByRoute(const NordicProjectJournalInput& in) const;
    double rateReserveForPeril(const NordicProjectJournalInput& in) const;
    double rateDiscountForTerm(const NordicProjectJournalInput& in) const;
    double rateReserveByRoute(const NordicProjectJournalInput& in) const;
    double rateLoadingByClass(const NordicProjectJournalInput& in) const;
    double rateLoadingByAge(const NordicProjectJournalInput& in) const;
    double rateCommissionForTerm(const NordicProjectJournalInput& in) const;
    double rateLoading(const NordicProjectJournalInput& in) const;
    double rateSurchargeByClass(const NordicProjectJournalInput& in) const;
    std::vector<std::string> validate(const NordicProjectJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
