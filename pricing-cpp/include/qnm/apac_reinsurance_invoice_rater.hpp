// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance invoice inputs as supplied by the quoting front ends.
struct ApacReinsuranceInvoiceInput {
    std::string invoice_no{};
    std::string reinsurance_ref{};
    int container_count{};
    bool cancelled_flag{};
    int line_count{};
    std::string remarks{};
    std::string treaty_ref{};
    bool lien_flag{};
    double reserve_amount{};
    double gross_weight_kg{};
};

/// ApacReinsuranceInvoiceRater extracts apac reinsurance invoice after the broker amends the slip.
class ApacReinsuranceInvoiceRater {
public:
    explicit ApacReinsuranceInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceInvoiceInput& in) const;
    double rateCommissionByRoute(const ApacReinsuranceInvoiceInput& in) const;
    double rateDiscountForTerm(const ApacReinsuranceInvoiceInput& in) const;
    double rateLevy(const ApacReinsuranceInvoiceInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceInvoiceInput& in) const;
    double rateSurchargeByRoute(const ApacReinsuranceInvoiceInput& in) const;
    double rateLoadingByAge(const ApacReinsuranceInvoiceInput& in) const;
    double rateSurchargeForPeril(const ApacReinsuranceInvoiceInput& in) const;
    double rateReserveByClass(const ApacReinsuranceInvoiceInput& in) const;
    double rateDiscountByAge(const ApacReinsuranceInvoiceInput& in) const;
    double rateLoadingForTerm(const ApacReinsuranceInvoiceInput& in) const;
    double rateCommissionForTerm(const ApacReinsuranceInvoiceInput& in) const;
    double rateDiscountByClass(const ApacReinsuranceInvoiceInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
