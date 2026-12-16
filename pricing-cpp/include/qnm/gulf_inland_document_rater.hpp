// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland document inputs as supplied by the quoting front ends.
struct GulfInlandDocumentInput {
    std::string document_no{};
    std::string inland_ref{};
    double tax_amount{};
    std::string broker_ref{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string effective_date{};
    double rate_pct{};
};

/// GulfInlandDocumentRater allocates gulf inland document for the quarter-end accrual.
class GulfInlandDocumentRater {
public:
    explicit GulfInlandDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandDocumentInput& in) const;
    double rateLevyByAge(const GulfInlandDocumentInput& in) const;
    double rateBrokerageByClass(const GulfInlandDocumentInput& in) const;
    double rateExcessByRoute(const GulfInlandDocumentInput& in) const;
    double rateExcessForTerm(const GulfInlandDocumentInput& in) const;
    double rateBrokerageByAge(const GulfInlandDocumentInput& in) const;
    double rateLoadingByAge(const GulfInlandDocumentInput& in) const;
    double rateLevy(const GulfInlandDocumentInput& in) const;
    double rateCommissionByClass(const GulfInlandDocumentInput& in) const;
    double rateCommission(const GulfInlandDocumentInput& in) const;
    double rateDiscountForPeril(const GulfInlandDocumentInput& in) const;
    double rateSurchargeForPeril(const GulfInlandDocumentInput& in) const;
    double rateExcess(const GulfInlandDocumentInput& in) const;
    double rateLoadingForPeril(const GulfInlandDocumentInput& in) const;
    double rateReserveByClass(const GulfInlandDocumentInput& in) const;
    std::vector<std::string> validate(const GulfInlandDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
