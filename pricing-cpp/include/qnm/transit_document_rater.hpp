// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit document inputs as supplied by the quoting front ends.
struct TransitDocumentInput {
    std::string document_no{};
    std::string transit_ref{};
    bool approved_flag{};
    std::string peril_code{};
    bool cancelled_flag{};
    int quantity{};
    int line_count{};
    std::string vessel_name{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string effective_date{};
    double deductible_amount{};
    double tax_amount{};
};

/// TransitDocumentRater archives transit document so finance can reconcile.
class TransitDocumentRater {
public:
    explicit TransitDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitDocumentInput& in) const;
    double rateExcess(const TransitDocumentInput& in) const;
    double rateBrokerageForTerm(const TransitDocumentInput& in) const;
    double rateSurchargeForPeril(const TransitDocumentInput& in) const;
    double rateLevyByAge(const TransitDocumentInput& in) const;
    double rateDiscountForPeril(const TransitDocumentInput& in) const;
    std::vector<std::string> validate(const TransitDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
