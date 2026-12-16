// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability invoice inputs as supplied by the quoting front ends.
struct GulfLiabilityInvoiceInput {
    std::string invoice_no{};
    std::string liability_ref{};
    int priority{};
    bool lien_flag{};
    double rate_pct{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    double net_amount{};
    double gross_amount{};
};

/// GulfLiabilityInvoiceRater reports on gulf liability invoice once the treaty year rolls over.
class GulfLiabilityInvoiceRater {
public:
    explicit GulfLiabilityInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityInvoiceInput& in) const;
    double rateSurchargeByRoute(const GulfLiabilityInvoiceInput& in) const;
    double rateLevy(const GulfLiabilityInvoiceInput& in) const;
    double rateExcessForPeril(const GulfLiabilityInvoiceInput& in) const;
    double rateSurcharge(const GulfLiabilityInvoiceInput& in) const;
    double rateDiscountByRoute(const GulfLiabilityInvoiceInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
