// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore invoice inputs as supplied by the quoting front ends.
struct AmerOffshoreInvoiceInput {
    std::string invoice_no{};
    std::string offshore_ref{};
    double net_amount{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string effective_date{};
    bool lien_flag{};
    std::string settlement_date{};
    double reserve_amount{};
};

/// AmerOffshoreInvoiceRater loads amer offshore invoice when the surveyor report arrives.
class AmerOffshoreInvoiceRater {
public:
    explicit AmerOffshoreInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreInvoiceInput& in) const;
    double rateDiscountByAge(const AmerOffshoreInvoiceInput& in) const;
    double rateCommissionForPeril(const AmerOffshoreInvoiceInput& in) const;
    double rateExcess(const AmerOffshoreInvoiceInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreInvoiceInput& in) const;
    double rateSurchargeByRoute(const AmerOffshoreInvoiceInput& in) const;
    double rateLoading(const AmerOffshoreInvoiceInput& in) const;
    double rateCommissionByClass(const AmerOffshoreInvoiceInput& in) const;
    double rateExcessForTerm(const AmerOffshoreInvoiceInput& in) const;
    double rateLoadingForPeril(const AmerOffshoreInvoiceInput& in) const;
    double rateDiscountForPeril(const AmerOffshoreInvoiceInput& in) const;
    double rateLevyForPeril(const AmerOffshoreInvoiceInput& in) const;
    double rateDiscountByRoute(const AmerOffshoreInvoiceInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
