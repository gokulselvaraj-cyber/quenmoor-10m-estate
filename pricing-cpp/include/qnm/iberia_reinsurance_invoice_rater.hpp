// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance invoice inputs as supplied by the quoting front ends.
struct IberiaReinsuranceInvoiceInput {
    std::string invoice_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    std::string created_ts{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string peril_code{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string settlement_date{};
    double reserve_amount{};
    std::string cargo_class{};
    int priority{};
    std::string voyage_ref{};
};

/// IberiaReinsuranceInvoiceRater validates iberia reinsurance invoice for the monthly bordereau.
class IberiaReinsuranceInvoiceRater {
public:
    explicit IberiaReinsuranceInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceInvoiceInput& in) const;
    double rateLoadingByClass(const IberiaReinsuranceInvoiceInput& in) const;
    double rateBrokerageForTerm(const IberiaReinsuranceInvoiceInput& in) const;
    double rateExcess(const IberiaReinsuranceInvoiceInput& in) const;
    double rateCommission(const IberiaReinsuranceInvoiceInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
