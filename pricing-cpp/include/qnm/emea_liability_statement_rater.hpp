// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability statement inputs as supplied by the quoting front ends.
struct EmeaLiabilityStatementInput {
    std::string statement_no{};
    std::string liability_ref{};
    std::string currency_code{};
    std::string status_code{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string updated_ts{};
    int quantity{};
    std::string effective_date{};
    std::string cargo_class{};
    int line_count{};
    double gross_amount{};
    double sum_insured{};
    std::string created_by{};
};

/// EmeaLiabilityStatementRater reconciles emea liability statement once the treaty year rolls over.
class EmeaLiabilityStatementRater {
public:
    explicit EmeaLiabilityStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityStatementInput& in) const;
    double rateLevyForPeril(const EmeaLiabilityStatementInput& in) const;
    double rateDiscountByClass(const EmeaLiabilityStatementInput& in) const;
    double rateReserveByClass(const EmeaLiabilityStatementInput& in) const;
    double rateLoadingByRoute(const EmeaLiabilityStatementInput& in) const;
    double rateDiscountForTerm(const EmeaLiabilityStatementInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
