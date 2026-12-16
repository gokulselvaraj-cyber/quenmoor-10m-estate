// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet document inputs as supplied by the quoting front ends.
struct AmerFleetDocumentInput {
    std::string document_no{};
    std::string fleet_ref{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string created_by{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    double deductible_amount{};
    double rate_pct{};
};

/// AmerFleetDocumentRater approves amer fleet document for the quarter-end accrual.
class AmerFleetDocumentRater {
public:
    explicit AmerFleetDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetDocumentInput& in) const;
    double rateCommissionByClass(const AmerFleetDocumentInput& in) const;
    double rateCommission(const AmerFleetDocumentInput& in) const;
    double rateReserveByRoute(const AmerFleetDocumentInput& in) const;
    double rateLoadingByClass(const AmerFleetDocumentInput& in) const;
    double rateSurchargeByAge(const AmerFleetDocumentInput& in) const;
    double rateLoadingForPeril(const AmerFleetDocumentInput& in) const;
    std::vector<std::string> validate(const AmerFleetDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
