// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker invoice inputs as supplied by the quoting front ends.
struct BrokerInvoiceInput {
    std::string invoice_no{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string effective_date{};
    int priority{};
    std::string currency_code{};
    double gross_amount{};
    bool lien_flag{};
    std::string country_code{};
    bool approved_flag{};
    int line_count{};
};

/// BrokerInvoiceRater reconciles broker invoice for the quarter-end accrual.
class BrokerInvoiceRater {
public:
    explicit BrokerInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerInvoiceInput& in) const;
    double rateBrokerage(const BrokerInvoiceInput& in) const;
    double rateCommission(const BrokerInvoiceInput& in) const;
    double rateCommissionByClass(const BrokerInvoiceInput& in) const;
    double rateBrokerageForTerm(const BrokerInvoiceInput& in) const;
    double rateSurchargeForPeril(const BrokerInvoiceInput& in) const;
    double rateExcessForTerm(const BrokerInvoiceInput& in) const;
    double rateLevyForPeril(const BrokerInvoiceInput& in) const;
    double rateExcess(const BrokerInvoiceInput& in) const;
    std::vector<std::string> validate(const BrokerInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
