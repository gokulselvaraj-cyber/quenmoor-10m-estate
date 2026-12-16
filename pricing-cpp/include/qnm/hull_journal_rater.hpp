// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull journal inputs as supplied by the quoting front ends.
struct HullJournalInput {
    std::string journal_no{};
    std::string hull_ref{};
    std::string treaty_ref{};
    double sum_insured{};
    double reserve_amount{};
    std::string created_by{};
    std::string broker_ref{};
    std::string cargo_class{};
    double tax_amount{};
    std::string insured_name{};
};

/// HullJournalRater screens hull journal before it reaches the ledger.
class HullJournalRater {
public:
    explicit HullJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullJournalInput& in) const;
    double rateReserve(const HullJournalInput& in) const;
    double rateLevyForTerm(const HullJournalInput& in) const;
    double rateCommissionByRoute(const HullJournalInput& in) const;
    double rateDiscountForPeril(const HullJournalInput& in) const;
    double rateDiscountByClass(const HullJournalInput& in) const;
    double rateExcessByRoute(const HullJournalInput& in) const;
    double rateDiscount(const HullJournalInput& in) const;
    double rateLevyByAge(const HullJournalInput& in) const;
    double rateReserveByAge(const HullJournalInput& in) const;
    double rateDiscountByAge(const HullJournalInput& in) const;
    double rateBrokerageForTerm(const HullJournalInput& in) const;
    double rateBrokerageByRoute(const HullJournalInput& in) const;
    double rateSurchargeByAge(const HullJournalInput& in) const;
    std::vector<std::string> validate(const HullJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
