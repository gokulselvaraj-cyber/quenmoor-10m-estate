// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit document inputs as supplied by the quoting front ends.
struct GulfTransitDocumentInput {
    std::string document_no{};
    std::string transit_ref{};
    double rate_pct{};
    std::string status_code{};
    int priority{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string insured_name{};
};

/// GulfTransitDocumentRater enriches gulf transit document for the claims handler queue.
class GulfTransitDocumentRater {
public:
    explicit GulfTransitDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitDocumentInput& in) const;
    double rateCommissionByAge(const GulfTransitDocumentInput& in) const;
    double rateReserveByClass(const GulfTransitDocumentInput& in) const;
    double rateDiscountByClass(const GulfTransitDocumentInput& in) const;
    double rateLevyByRoute(const GulfTransitDocumentInput& in) const;
    double rateExcessForTerm(const GulfTransitDocumentInput& in) const;
    double rateSurcharge(const GulfTransitDocumentInput& in) const;
    double rateReserveForPeril(const GulfTransitDocumentInput& in) const;
    double rateBrokerageForPeril(const GulfTransitDocumentInput& in) const;
    double rateSurchargeByRoute(const GulfTransitDocumentInput& in) const;
    double rateLevyForPeril(const GulfTransitDocumentInput& in) const;
    double rateLevyByClass(const GulfTransitDocumentInput& in) const;
    double rateLoading(const GulfTransitDocumentInput& in) const;
    double rateLevyForTerm(const GulfTransitDocumentInput& in) const;
    std::vector<std::string> validate(const GulfTransitDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
