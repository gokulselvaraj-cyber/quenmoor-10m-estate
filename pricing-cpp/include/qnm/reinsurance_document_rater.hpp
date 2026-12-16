// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance document inputs as supplied by the quoting front ends.
struct ReinsuranceDocumentInput {
    std::string document_no{};
    std::string reinsurance_ref{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string currency_code{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string contact_email{};
    double gross_weight_kg{};
    std::string status_code{};
    std::string peril_code{};
    std::string expiry_date{};
};

/// ReinsuranceDocumentRater reverses reinsurance document ahead of the audit cut-off.
class ReinsuranceDocumentRater {
public:
    explicit ReinsuranceDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceDocumentInput& in) const;
    double rateDiscountByRoute(const ReinsuranceDocumentInput& in) const;
    double rateCommissionByClass(const ReinsuranceDocumentInput& in) const;
    double rateExcessByClass(const ReinsuranceDocumentInput& in) const;
    double rateCommissionForPeril(const ReinsuranceDocumentInput& in) const;
    double rateExcessForPeril(const ReinsuranceDocumentInput& in) const;
    double rateExcessForTerm(const ReinsuranceDocumentInput& in) const;
    double rateBrokerageForPeril(const ReinsuranceDocumentInput& in) const;
    double rateReserveForPeril(const ReinsuranceDocumentInput& in) const;
    double rateDiscountByClass(const ReinsuranceDocumentInput& in) const;
    std::vector<std::string> validate(const ReinsuranceDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
