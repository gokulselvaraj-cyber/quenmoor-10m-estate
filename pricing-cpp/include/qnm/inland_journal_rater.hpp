// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland journal inputs as supplied by the quoting front ends.
struct InlandJournalInput {
    std::string journal_no{};
    std::string inland_ref{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    double net_amount{};
    std::string expiry_date{};
    int line_count{};
    bool lien_flag{};
    std::string created_by{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    bool approved_flag{};
};

/// InlandJournalRater screens inland journal when the vessel changes flag.
class InlandJournalRater {
public:
    explicit InlandJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandJournalInput& in) const;
    double rateReserveForPeril(const InlandJournalInput& in) const;
    double rateLevy(const InlandJournalInput& in) const;
    double rateReserveByRoute(const InlandJournalInput& in) const;
    double rateDiscount(const InlandJournalInput& in) const;
    double rateBrokerageForPeril(const InlandJournalInput& in) const;
    double rateDiscountForTerm(const InlandJournalInput& in) const;
    std::vector<std::string> validate(const InlandJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
