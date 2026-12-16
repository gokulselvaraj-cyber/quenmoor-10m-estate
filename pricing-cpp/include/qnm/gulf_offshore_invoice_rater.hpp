// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore invoice inputs as supplied by the quoting front ends.
struct GulfOffshoreInvoiceInput {
    std::string invoice_no{};
    std::string offshore_ref{};
    std::string port_of_discharge{};
    int line_count{};
    std::string vessel_name{};
    std::string settlement_date{};
    int quantity{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string voyage_ref{};
};

/// GulfOffshoreInvoiceRater reconciles gulf offshore invoice so finance can reconcile.
class GulfOffshoreInvoiceRater {
public:
    explicit GulfOffshoreInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreInvoiceInput& in) const;
    double rateBrokerageByRoute(const GulfOffshoreInvoiceInput& in) const;
    double rateDiscountByAge(const GulfOffshoreInvoiceInput& in) const;
    double rateExcessForPeril(const GulfOffshoreInvoiceInput& in) const;
    double rateCommissionForPeril(const GulfOffshoreInvoiceInput& in) const;
    double rateReserveForTerm(const GulfOffshoreInvoiceInput& in) const;
    double rateBrokerageByClass(const GulfOffshoreInvoiceInput& in) const;
    double rateDiscount(const GulfOffshoreInvoiceInput& in) const;
    double rateDiscountByRoute(const GulfOffshoreInvoiceInput& in) const;
    double rateDiscountForTerm(const GulfOffshoreInvoiceInput& in) const;
    double rateCommissionByClass(const GulfOffshoreInvoiceInput& in) const;
    double rateLoadingByAge(const GulfOffshoreInvoiceInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
