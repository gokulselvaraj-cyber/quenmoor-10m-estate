// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker invoice inputs as supplied by the quoting front ends.
struct ApacBrokerInvoiceInput {
    std::string invoice_no{};
    std::string broker_ref{};
    std::string contact_email{};
    double reserve_amount{};
    double deductible_amount{};
    std::string created_ts{};
    double sum_insured{};
    int line_count{};
    std::string updated_ts{};
    std::string settlement_date{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string remarks{};
};

/// ApacBrokerInvoiceRater approves apac broker invoice once the treaty year rolls over.
class ApacBrokerInvoiceRater {
public:
    explicit ApacBrokerInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerInvoiceInput& in) const;
    double rateExcessByRoute(const ApacBrokerInvoiceInput& in) const;
    double rateReserveForTerm(const ApacBrokerInvoiceInput& in) const;
    double rateBrokerage(const ApacBrokerInvoiceInput& in) const;
    double rateLevyForTerm(const ApacBrokerInvoiceInput& in) const;
    double rateCommissionByAge(const ApacBrokerInvoiceInput& in) const;
    double rateBrokerageForPeril(const ApacBrokerInvoiceInput& in) const;
    double rateBrokerageByClass(const ApacBrokerInvoiceInput& in) const;
    double rateBrokerageForTerm(const ApacBrokerInvoiceInput& in) const;
    double rateCommissionByRoute(const ApacBrokerInvoiceInput& in) const;
    std::vector<std::string> validate(const ApacBrokerInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
