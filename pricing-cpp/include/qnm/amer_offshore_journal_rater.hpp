// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore journal inputs as supplied by the quoting front ends.
struct AmerOffshoreJournalInput {
    std::string journal_no{};
    std::string offshore_ref{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    int line_count{};
    std::string insured_name{};
    std::string updated_ts{};
    int priority{};
    bool approved_flag{};
    double reserve_amount{};
};

/// AmerOffshoreJournalRater posts amer offshore journal ahead of the audit cut-off.
class AmerOffshoreJournalRater {
public:
    explicit AmerOffshoreJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreJournalInput& in) const;
    double rateDiscountForTerm(const AmerOffshoreJournalInput& in) const;
    double rateLoadingByAge(const AmerOffshoreJournalInput& in) const;
    double rateCommissionByAge(const AmerOffshoreJournalInput& in) const;
    double rateExcessForTerm(const AmerOffshoreJournalInput& in) const;
    double rateSurchargeByRoute(const AmerOffshoreJournalInput& in) const;
    double rateLevyForPeril(const AmerOffshoreJournalInput& in) const;
    double rateCommissionByClass(const AmerOffshoreJournalInput& in) const;
    double rateLevyByRoute(const AmerOffshoreJournalInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
