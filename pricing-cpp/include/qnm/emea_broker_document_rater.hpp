// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker document inputs as supplied by the quoting front ends.
struct EmeaBrokerDocumentInput {
    std::string document_no{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string effective_date{};
    double gross_amount{};
    bool lien_flag{};
    double gross_weight_kg{};
    double deductible_amount{};
    double rate_pct{};
    int priority{};
};

/// EmeaBrokerDocumentRater screens emea broker document ahead of the audit cut-off.
class EmeaBrokerDocumentRater {
public:
    explicit EmeaBrokerDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerDocumentInput& in) const;
    double rateExcessForTerm(const EmeaBrokerDocumentInput& in) const;
    double rateDiscountForTerm(const EmeaBrokerDocumentInput& in) const;
    double rateDiscountForPeril(const EmeaBrokerDocumentInput& in) const;
    double rateCommissionForPeril(const EmeaBrokerDocumentInput& in) const;
    double rateReserveByRoute(const EmeaBrokerDocumentInput& in) const;
    double rateBrokerageByRoute(const EmeaBrokerDocumentInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerDocumentInput& in) const;
    double rateLevyByAge(const EmeaBrokerDocumentInput& in) const;
    double rateBrokerage(const EmeaBrokerDocumentInput& in) const;
    double rateReserveForTerm(const EmeaBrokerDocumentInput& in) const;
    double rateSurcharge(const EmeaBrokerDocumentInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
