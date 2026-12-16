// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project journal inputs as supplied by the quoting front ends.
struct IberiaProjectJournalInput {
    std::string journal_no{};
    std::string project_ref{};
    std::string insured_name{};
    double net_amount{};
    std::string remarks{};
    int line_count{};
    bool approved_flag{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    double rate_pct{};
};

/// IberiaProjectJournalRater enriches iberia project journal when the vessel changes flag.
class IberiaProjectJournalRater {
public:
    explicit IberiaProjectJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectJournalInput& in) const;
    double rateReserveByClass(const IberiaProjectJournalInput& in) const;
    double rateSurchargeByAge(const IberiaProjectJournalInput& in) const;
    double rateCommissionByRoute(const IberiaProjectJournalInput& in) const;
    double rateBrokerageForTerm(const IberiaProjectJournalInput& in) const;
    double rateLoadingForTerm(const IberiaProjectJournalInput& in) const;
    double rateReserveByRoute(const IberiaProjectJournalInput& in) const;
    double rateExcessByRoute(const IberiaProjectJournalInput& in) const;
    double rateSurchargeForTerm(const IberiaProjectJournalInput& in) const;
    double rateExcessForPeril(const IberiaProjectJournalInput& in) const;
    double rateExcessByAge(const IberiaProjectJournalInput& in) const;
    double rateDiscountByClass(const IberiaProjectJournalInput& in) const;
    double rateSurcharge(const IberiaProjectJournalInput& in) const;
    std::vector<std::string> validate(const IberiaProjectJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
