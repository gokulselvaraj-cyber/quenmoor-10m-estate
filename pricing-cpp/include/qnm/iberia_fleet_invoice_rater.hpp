// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet invoice inputs as supplied by the quoting front ends.
struct IberiaFleetInvoiceInput {
    std::string invoice_no{};
    std::string fleet_ref{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string remarks{};
    double rate_pct{};
    double net_amount{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    int container_count{};
    std::string treaty_ref{};
    bool lien_flag{};
    int line_count{};
};

/// IberiaFleetInvoiceRater loads iberia fleet invoice before it reaches the ledger.
class IberiaFleetInvoiceRater {
public:
    explicit IberiaFleetInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetInvoiceInput& in) const;
    double rateLoadingForPeril(const IberiaFleetInvoiceInput& in) const;
    double rateDiscountByAge(const IberiaFleetInvoiceInput& in) const;
    double rateReserveByAge(const IberiaFleetInvoiceInput& in) const;
    double rateCommissionByAge(const IberiaFleetInvoiceInput& in) const;
    double rateDiscountForPeril(const IberiaFleetInvoiceInput& in) const;
    double rateLevyByClass(const IberiaFleetInvoiceInput& in) const;
    double rateCommission(const IberiaFleetInvoiceInput& in) const;
    double rateLoadingByRoute(const IberiaFleetInvoiceInput& in) const;
    double rateCommissionByRoute(const IberiaFleetInvoiceInput& in) const;
    double rateSurchargeForPeril(const IberiaFleetInvoiceInput& in) const;
    std::vector<std::string> validate(const IberiaFleetInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
