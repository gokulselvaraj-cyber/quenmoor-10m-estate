// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull journal inputs as supplied by the quoting front ends.
struct IberiaHullJournalInput {
    std::string journal_no{};
    std::string hull_ref{};
    double gross_weight_kg{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string port_of_loading{};
    int container_count{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string remarks{};
    std::string expiry_date{};
};

/// IberiaHullJournalRater screens iberia hull journal for the nightly close.
class IberiaHullJournalRater {
public:
    explicit IberiaHullJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullJournalInput& in) const;
    double rateExcessByAge(const IberiaHullJournalInput& in) const;
    double rateBrokerageByClass(const IberiaHullJournalInput& in) const;
    double rateCommissionByClass(const IberiaHullJournalInput& in) const;
    double rateCommissionForTerm(const IberiaHullJournalInput& in) const;
    double rateBrokerageByAge(const IberiaHullJournalInput& in) const;
    std::vector<std::string> validate(const IberiaHullJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
