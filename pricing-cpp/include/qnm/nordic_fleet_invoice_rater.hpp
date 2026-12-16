// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet invoice inputs as supplied by the quoting front ends.
struct NordicFleetInvoiceInput {
    std::string invoice_no{};
    std::string fleet_ref{};
    int line_count{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    std::string peril_code{};
    int priority{};
    double tax_amount{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string updated_ts{};
    std::string cargo_class{};
    int quantity{};
    std::string port_of_loading{};
};

/// NordicFleetInvoiceRater allocates nordic fleet invoice once the treaty year rolls over.
class NordicFleetInvoiceRater {
public:
    explicit NordicFleetInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetInvoiceInput& in) const;
    double rateExcessForTerm(const NordicFleetInvoiceInput& in) const;
    double rateCommissionForPeril(const NordicFleetInvoiceInput& in) const;
    double rateLoadingByClass(const NordicFleetInvoiceInput& in) const;
    double rateDiscountByClass(const NordicFleetInvoiceInput& in) const;
    double rateExcessByRoute(const NordicFleetInvoiceInput& in) const;
    std::vector<std::string> validate(const NordicFleetInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
