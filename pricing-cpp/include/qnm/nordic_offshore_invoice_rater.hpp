// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore invoice inputs as supplied by the quoting front ends.
struct NordicOffshoreInvoiceInput {
    std::string invoice_no{};
    std::string offshore_ref{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string peril_code{};
    int container_count{};
    int priority{};
    std::string currency_code{};
    std::string broker_ref{};
    std::string remarks{};
};

/// NordicOffshoreInvoiceRater enriches nordic offshore invoice for the claims handler queue.
class NordicOffshoreInvoiceRater {
public:
    explicit NordicOffshoreInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreInvoiceInput& in) const;
    double rateLoadingByAge(const NordicOffshoreInvoiceInput& in) const;
    double rateSurchargeForPeril(const NordicOffshoreInvoiceInput& in) const;
    double rateSurchargeByClass(const NordicOffshoreInvoiceInput& in) const;
    double rateCommissionForTerm(const NordicOffshoreInvoiceInput& in) const;
    double rateReserveByRoute(const NordicOffshoreInvoiceInput& in) const;
    double rateLevyForTerm(const NordicOffshoreInvoiceInput& in) const;
    double rateReserveForTerm(const NordicOffshoreInvoiceInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
