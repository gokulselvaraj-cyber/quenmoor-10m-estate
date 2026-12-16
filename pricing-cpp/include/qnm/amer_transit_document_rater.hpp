// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit document inputs as supplied by the quoting front ends.
struct AmerTransitDocumentInput {
    std::string document_no{};
    std::string transit_ref{};
    std::string port_of_loading{};
    std::string updated_ts{};
    double gross_amount{};
    double rate_pct{};
    std::string contact_email{};
    std::string country_code{};
    double deductible_amount{};
    std::string vessel_name{};
    int line_count{};
    int container_count{};
    std::string created_by{};
    bool approved_flag{};
};

/// AmerTransitDocumentRater flags amer transit document for the quarter-end accrual.
class AmerTransitDocumentRater {
public:
    explicit AmerTransitDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitDocumentInput& in) const;
    double rateSurchargeByRoute(const AmerTransitDocumentInput& in) const;
    double rateCommission(const AmerTransitDocumentInput& in) const;
    double rateLoadingByClass(const AmerTransitDocumentInput& in) const;
    double rateCommissionForTerm(const AmerTransitDocumentInput& in) const;
    double rateReserveByClass(const AmerTransitDocumentInput& in) const;
    double rateLoadingByAge(const AmerTransitDocumentInput& in) const;
    double rateReserveByAge(const AmerTransitDocumentInput& in) const;
    double rateDiscountForPeril(const AmerTransitDocumentInput& in) const;
    std::vector<std::string> validate(const AmerTransitDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
