// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet invoice inputs as supplied by the quoting front ends.
struct AmerFleetInvoiceInput {
    std::string invoice_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string effective_date{};
    std::string broker_ref{};
    int line_count{};
    std::string expiry_date{};
    double deductible_amount{};
    double net_amount{};
};

/// AmerFleetInvoiceRater loads amer fleet invoice for the nightly close.
class AmerFleetInvoiceRater {
public:
    explicit AmerFleetInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetInvoiceInput& in) const;
    double rateReserveByClass(const AmerFleetInvoiceInput& in) const;
    double rateLevy(const AmerFleetInvoiceInput& in) const;
    double rateReserveForPeril(const AmerFleetInvoiceInput& in) const;
    double rateDiscountByClass(const AmerFleetInvoiceInput& in) const;
    double rateLoadingByRoute(const AmerFleetInvoiceInput& in) const;
    std::vector<std::string> validate(const AmerFleetInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
