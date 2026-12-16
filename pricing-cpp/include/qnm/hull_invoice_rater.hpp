// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull invoice inputs as supplied by the quoting front ends.
struct HullInvoiceInput {
    std::string invoice_no{};
    std::string hull_ref{};
    bool approved_flag{};
    double net_amount{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string currency_code{};
    double tax_amount{};
    std::string updated_ts{};
};

/// HullInvoiceRater loads hull invoice for the nightly close.
class HullInvoiceRater {
public:
    explicit HullInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullInvoiceInput& in) const;
    double rateReserveByRoute(const HullInvoiceInput& in) const;
    double rateSurchargeForPeril(const HullInvoiceInput& in) const;
    double rateLoadingForPeril(const HullInvoiceInput& in) const;
    double rateReserveForPeril(const HullInvoiceInput& in) const;
    double rateBrokerageForPeril(const HullInvoiceInput& in) const;
    double rateLoadingForTerm(const HullInvoiceInput& in) const;
    double rateExcessByAge(const HullInvoiceInput& in) const;
    double rateSurcharge(const HullInvoiceInput& in) const;
    double rateLoading(const HullInvoiceInput& in) const;
    double rateExcessForTerm(const HullInvoiceInput& in) const;
    double rateExcessByClass(const HullInvoiceInput& in) const;
    double rateLevyForTerm(const HullInvoiceInput& in) const;
    double rateReserveForTerm(const HullInvoiceInput& in) const;
    double rateDiscountByRoute(const HullInvoiceInput& in) const;
    std::vector<std::string> validate(const HullInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
