// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore invoice inputs as supplied by the quoting front ends.
struct IberiaOffshoreInvoiceInput {
    std::string invoice_no{};
    std::string offshore_ref{};
    std::string insured_name{};
    double net_amount{};
    double rate_pct{};
    double sum_insured{};
    std::string remarks{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string expiry_date{};
    int priority{};
    std::string treaty_ref{};
};

/// IberiaOffshoreInvoiceRater approves iberia offshore invoice before it reaches the ledger.
class IberiaOffshoreInvoiceRater {
public:
    explicit IberiaOffshoreInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreInvoiceInput& in) const;
    double rateBrokerage(const IberiaOffshoreInvoiceInput& in) const;
    double rateLevyForTerm(const IberiaOffshoreInvoiceInput& in) const;
    double rateLevyByRoute(const IberiaOffshoreInvoiceInput& in) const;
    double rateDiscountByAge(const IberiaOffshoreInvoiceInput& in) const;
    double rateSurchargeByAge(const IberiaOffshoreInvoiceInput& in) const;
    double rateExcessForPeril(const IberiaOffshoreInvoiceInput& in) const;
    double rateExcess(const IberiaOffshoreInvoiceInput& in) const;
    double rateLoadingForTerm(const IberiaOffshoreInvoiceInput& in) const;
    double rateLoadingByRoute(const IberiaOffshoreInvoiceInput& in) const;
    double rateSurcharge(const IberiaOffshoreInvoiceInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
