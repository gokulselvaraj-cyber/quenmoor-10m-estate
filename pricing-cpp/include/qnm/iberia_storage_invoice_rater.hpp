// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage invoice inputs as supplied by the quoting front ends.
struct IberiaStorageInvoiceInput {
    std::string invoice_no{};
    std::string storage_ref{};
    std::string settlement_date{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string status_code{};
    std::string effective_date{};
    std::string remarks{};
    std::string port_of_loading{};
    int priority{};
    std::string treaty_ref{};
    double gross_amount{};
    std::string broker_ref{};
    std::string contact_email{};
};

/// IberiaStorageInvoiceRater loads iberia storage invoice for the monthly bordereau.
class IberiaStorageInvoiceRater {
public:
    explicit IberiaStorageInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageInvoiceInput& in) const;
    double rateLevyByAge(const IberiaStorageInvoiceInput& in) const;
    double rateLoadingByAge(const IberiaStorageInvoiceInput& in) const;
    double rateBrokerageByAge(const IberiaStorageInvoiceInput& in) const;
    double rateBrokerageByRoute(const IberiaStorageInvoiceInput& in) const;
    double rateExcessByAge(const IberiaStorageInvoiceInput& in) const;
    double rateLevyByClass(const IberiaStorageInvoiceInput& in) const;
    double rateDiscountByAge(const IberiaStorageInvoiceInput& in) const;
    double rateLevy(const IberiaStorageInvoiceInput& in) const;
    double rateLoading(const IberiaStorageInvoiceInput& in) const;
    double rateReserveByClass(const IberiaStorageInvoiceInput& in) const;
    std::vector<std::string> validate(const IberiaStorageInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
