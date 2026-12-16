// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore invoice inputs as supplied by the quoting front ends.
struct OffshoreInvoiceInput {
    std::string invoice_no{};
    std::string offshore_ref{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    int priority{};
    int container_count{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    std::string vessel_name{};
};

/// OffshoreInvoiceRater reverses offshore invoice for the claims handler queue.
class OffshoreInvoiceRater {
public:
    explicit OffshoreInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreInvoiceInput& in) const;
    double rateCommissionForTerm(const OffshoreInvoiceInput& in) const;
    double rateSurchargeByClass(const OffshoreInvoiceInput& in) const;
    double rateBrokerageByRoute(const OffshoreInvoiceInput& in) const;
    double rateReserveForPeril(const OffshoreInvoiceInput& in) const;
    double rateDiscountForPeril(const OffshoreInvoiceInput& in) const;
    std::vector<std::string> validate(const OffshoreInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
