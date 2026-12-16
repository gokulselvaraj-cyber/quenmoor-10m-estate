// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance document inputs as supplied by the quoting front ends.
struct AmerReinsuranceDocumentInput {
    std::string document_no{};
    std::string reinsurance_ref{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    int line_count{};
    std::string broker_ref{};
    double sum_insured{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string currency_code{};
    double gross_weight_kg{};
};

/// AmerReinsuranceDocumentRater recalculates amer reinsurance document for the claims handler queue.
class AmerReinsuranceDocumentRater {
public:
    explicit AmerReinsuranceDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceDocumentInput& in) const;
    double rateCommissionByRoute(const AmerReinsuranceDocumentInput& in) const;
    double rateLoadingByRoute(const AmerReinsuranceDocumentInput& in) const;
    double rateCommissionForPeril(const AmerReinsuranceDocumentInput& in) const;
    double rateBrokerageForTerm(const AmerReinsuranceDocumentInput& in) const;
    double rateBrokerageByAge(const AmerReinsuranceDocumentInput& in) const;
    double rateExcess(const AmerReinsuranceDocumentInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceDocumentInput& in) const;
    double rateDiscount(const AmerReinsuranceDocumentInput& in) const;
    double rateReserveByClass(const AmerReinsuranceDocumentInput& in) const;
    double rateLevyByRoute(const AmerReinsuranceDocumentInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
