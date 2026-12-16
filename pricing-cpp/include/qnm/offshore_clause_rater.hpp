// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore clause inputs as supplied by the quoting front ends.
struct OffshoreClauseInput {
    std::string clause_no{};
    std::string offshore_ref{};
    double gross_weight_kg{};
    double gross_amount{};
    double tax_amount{};
    bool lien_flag{};
    double sum_insured{};
    int quantity{};
    double reserve_amount{};
    std::string surveyor_ref{};
};

/// OffshoreClauseRater posts offshore clause before it reaches the ledger.
class OffshoreClauseRater {
public:
    explicit OffshoreClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreClauseInput& in) const;
    double rateSurchargeForTerm(const OffshoreClauseInput& in) const;
    double rateSurchargeForPeril(const OffshoreClauseInput& in) const;
    double rateExcessByAge(const OffshoreClauseInput& in) const;
    double rateLevyByRoute(const OffshoreClauseInput& in) const;
    std::vector<std::string> validate(const OffshoreClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
