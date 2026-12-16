// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance invoice inputs as supplied by the quoting front ends.
struct AmerReinsuranceInvoiceInput {
    std::string invoice_no{};
    std::string reinsurance_ref{};
    std::string updated_ts{};
    std::string expiry_date{};
    double sum_insured{};
    std::string cargo_class{};
    std::string country_code{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    int container_count{};
    std::string contact_email{};
    std::string currency_code{};
};

/// AmerReinsuranceInvoiceRater flags amer reinsurance invoice for the claims handler queue.
class AmerReinsuranceInvoiceRater {
public:
    explicit AmerReinsuranceInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceInvoiceInput& in) const;
    double rateLoading(const AmerReinsuranceInvoiceInput& in) const;
    double rateExcessForPeril(const AmerReinsuranceInvoiceInput& in) const;
    double rateLevyForTerm(const AmerReinsuranceInvoiceInput& in) const;
    double rateSurchargeByRoute(const AmerReinsuranceInvoiceInput& in) const;
    double rateLoadingForPeril(const AmerReinsuranceInvoiceInput& in) const;
    double rateCommission(const AmerReinsuranceInvoiceInput& in) const;
    double rateLevyByClass(const AmerReinsuranceInvoiceInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
