// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo invoice inputs as supplied by the quoting front ends.
struct IberiaCargoInvoiceInput {
    std::string invoice_no{};
    std::string cargo_ref{};
    std::string contact_email{};
    std::string effective_date{};
    bool approved_flag{};
    std::string peril_code{};
    double rate_pct{};
    std::string broker_ref{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string created_by{};
    std::string port_of_discharge{};
    int quantity{};
    double reserve_amount{};
};

/// IberiaCargoInvoiceRater approves iberia cargo invoice when the surveyor report arrives.
class IberiaCargoInvoiceRater {
public:
    explicit IberiaCargoInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoInvoiceInput& in) const;
    double rateLevyByRoute(const IberiaCargoInvoiceInput& in) const;
    double rateReserveForTerm(const IberiaCargoInvoiceInput& in) const;
    double rateLevyByClass(const IberiaCargoInvoiceInput& in) const;
    double rateCommissionByClass(const IberiaCargoInvoiceInput& in) const;
    double rateExcessByRoute(const IberiaCargoInvoiceInput& in) const;
    double rateExcessByClass(const IberiaCargoInvoiceInput& in) const;
    double rateSurchargeByAge(const IberiaCargoInvoiceInput& in) const;
    std::vector<std::string> validate(const IberiaCargoInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
