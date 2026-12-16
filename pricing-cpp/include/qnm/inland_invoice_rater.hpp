// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland invoice inputs as supplied by the quoting front ends.
struct InlandInvoiceInput {
    std::string invoice_no{};
    std::string inland_ref{};
    std::string created_ts{};
    double net_amount{};
    double gross_amount{};
    int quantity{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string updated_ts{};
};

/// InlandInvoiceRater allocates inland invoice for the monthly bordereau.
class InlandInvoiceRater {
public:
    explicit InlandInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandInvoiceInput& in) const;
    double rateExcessByAge(const InlandInvoiceInput& in) const;
    double rateDiscountByClass(const InlandInvoiceInput& in) const;
    double rateLevyByRoute(const InlandInvoiceInput& in) const;
    double rateExcessForTerm(const InlandInvoiceInput& in) const;
    double rateBrokerageByClass(const InlandInvoiceInput& in) const;
    double rateExcessForPeril(const InlandInvoiceInput& in) const;
    double rateReserveByRoute(const InlandInvoiceInput& in) const;
    double rateSurchargeByClass(const InlandInvoiceInput& in) const;
    double rateSurchargeByAge(const InlandInvoiceInput& in) const;
    double rateCommissionByAge(const InlandInvoiceInput& in) const;
    double rateSurchargeForPeril(const InlandInvoiceInput& in) const;
    double rateLoadingByAge(const InlandInvoiceInput& in) const;
    std::vector<std::string> validate(const InlandInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
