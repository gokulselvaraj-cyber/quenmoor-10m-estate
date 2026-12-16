// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance invoice inputs as supplied by the quoting front ends.
struct ReinsuranceInvoiceInput {
    std::string invoice_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string currency_code{};
    double gross_amount{};
    std::string port_of_loading{};
    double deductible_amount{};
};

/// ReinsuranceInvoiceRater archives reinsurance invoice when the surveyor report arrives.
class ReinsuranceInvoiceRater {
public:
    explicit ReinsuranceInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceInvoiceInput& in) const;
    double rateExcessByAge(const ReinsuranceInvoiceInput& in) const;
    double rateSurcharge(const ReinsuranceInvoiceInput& in) const;
    double rateExcessByClass(const ReinsuranceInvoiceInput& in) const;
    double rateSurchargeByClass(const ReinsuranceInvoiceInput& in) const;
    double rateLevyByClass(const ReinsuranceInvoiceInput& in) const;
    double rateBrokerage(const ReinsuranceInvoiceInput& in) const;
    std::vector<std::string> validate(const ReinsuranceInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
