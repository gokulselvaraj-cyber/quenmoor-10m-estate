// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland invoice inputs as supplied by the quoting front ends.
struct IberiaInlandInvoiceInput {
    std::string invoice_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    int line_count{};
    std::string vessel_name{};
    double tax_amount{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string effective_date{};
    double deductible_amount{};
    std::string currency_code{};
};

/// IberiaInlandInvoiceRater validates iberia inland invoice before it reaches the ledger.
class IberiaInlandInvoiceRater {
public:
    explicit IberiaInlandInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandInvoiceInput& in) const;
    double rateCommissionByAge(const IberiaInlandInvoiceInput& in) const;
    double rateExcessByClass(const IberiaInlandInvoiceInput& in) const;
    double rateExcessForTerm(const IberiaInlandInvoiceInput& in) const;
    double rateExcessByAge(const IberiaInlandInvoiceInput& in) const;
    double rateLevyForTerm(const IberiaInlandInvoiceInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandInvoiceInput& in) const;
    double rateCommission(const IberiaInlandInvoiceInput& in) const;
    double rateCommissionForTerm(const IberiaInlandInvoiceInput& in) const;
    double rateBrokerage(const IberiaInlandInvoiceInput& in) const;
    double rateSurchargeForPeril(const IberiaInlandInvoiceInput& in) const;
    double rateLoadingForPeril(const IberiaInlandInvoiceInput& in) const;
    double rateLoadingByAge(const IberiaInlandInvoiceInput& in) const;
    std::vector<std::string> validate(const IberiaInlandInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
