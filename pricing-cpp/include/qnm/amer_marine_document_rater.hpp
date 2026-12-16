// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine document inputs as supplied by the quoting front ends.
struct AmerMarineDocumentInput {
    std::string document_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    std::string currency_code{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string cargo_class{};
    double deductible_amount{};
    double tax_amount{};
    std::string created_by{};
    std::string created_ts{};
};

/// AmerMarineDocumentRater reverses amer marine document for the quarter-end accrual.
class AmerMarineDocumentRater {
public:
    explicit AmerMarineDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineDocumentInput& in) const;
    double rateLoading(const AmerMarineDocumentInput& in) const;
    double rateLevyForPeril(const AmerMarineDocumentInput& in) const;
    double rateExcessForTerm(const AmerMarineDocumentInput& in) const;
    double rateExcessByAge(const AmerMarineDocumentInput& in) const;
    double rateExcessForPeril(const AmerMarineDocumentInput& in) const;
    double rateCommissionByAge(const AmerMarineDocumentInput& in) const;
    double rateBrokerageForPeril(const AmerMarineDocumentInput& in) const;
    double rateLevyByAge(const AmerMarineDocumentInput& in) const;
    double rateExcess(const AmerMarineDocumentInput& in) const;
    double rateBrokerageByAge(const AmerMarineDocumentInput& in) const;
    double rateLevyForTerm(const AmerMarineDocumentInput& in) const;
    std::vector<std::string> validate(const AmerMarineDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
