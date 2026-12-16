// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker invoice inputs as supplied by the quoting front ends.
struct IberiaBrokerInvoiceInput {
    std::string invoice_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string peril_code{};
    double gross_weight_kg{};
    std::string cargo_class{};
    double sum_insured{};
    std::string created_ts{};
    double deductible_amount{};
};

/// IberiaBrokerInvoiceRater flags iberia broker invoice for sanction screening.
class IberiaBrokerInvoiceRater {
public:
    explicit IberiaBrokerInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerInvoiceInput& in) const;
    double rateLevyForTerm(const IberiaBrokerInvoiceInput& in) const;
    double rateCommissionForTerm(const IberiaBrokerInvoiceInput& in) const;
    double rateCommissionForPeril(const IberiaBrokerInvoiceInput& in) const;
    double rateBrokerageForTerm(const IberiaBrokerInvoiceInput& in) const;
    double rateReserveForTerm(const IberiaBrokerInvoiceInput& in) const;
    double rateReserve(const IberiaBrokerInvoiceInput& in) const;
    double rateDiscountByClass(const IberiaBrokerInvoiceInput& in) const;
    double rateSurchargeByClass(const IberiaBrokerInvoiceInput& in) const;
    double rateSurchargeByRoute(const IberiaBrokerInvoiceInput& in) const;
    double rateExcessByClass(const IberiaBrokerInvoiceInput& in) const;
    double rateReserveForPeril(const IberiaBrokerInvoiceInput& in) const;
    double rateSurchargeForPeril(const IberiaBrokerInvoiceInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
