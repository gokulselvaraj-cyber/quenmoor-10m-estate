// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland journal inputs as supplied by the quoting front ends.
struct AmerInlandJournalInput {
    std::string journal_no{};
    std::string inland_ref{};
    int priority{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    bool approved_flag{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string status_code{};
    int line_count{};
};

/// AmerInlandJournalRater flags amer inland journal so finance can reconcile.
class AmerInlandJournalRater {
public:
    explicit AmerInlandJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandJournalInput& in) const;
    double rateLoadingForTerm(const AmerInlandJournalInput& in) const;
    double rateReserveByAge(const AmerInlandJournalInput& in) const;
    double rateSurchargeByClass(const AmerInlandJournalInput& in) const;
    double rateLoadingByAge(const AmerInlandJournalInput& in) const;
    double rateSurchargeByAge(const AmerInlandJournalInput& in) const;
    double rateLevyForPeril(const AmerInlandJournalInput& in) const;
    double rateReserve(const AmerInlandJournalInput& in) const;
    double rateBrokerageByRoute(const AmerInlandJournalInput& in) const;
    double rateDiscountForTerm(const AmerInlandJournalInput& in) const;
    double rateCommissionForTerm(const AmerInlandJournalInput& in) const;
    double rateDiscountByAge(const AmerInlandJournalInput& in) const;
    std::vector<std::string> validate(const AmerInlandJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
