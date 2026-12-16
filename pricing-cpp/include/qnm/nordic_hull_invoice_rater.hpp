// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull invoice inputs as supplied by the quoting front ends.
struct NordicHullInvoiceInput {
    std::string invoice_no{};
    std::string hull_ref{};
    int container_count{};
    std::string remarks{};
    bool cancelled_flag{};
    std::string vessel_name{};
    std::string cargo_class{};
    double net_amount{};
    std::string treaty_ref{};
};

/// NordicHullInvoiceRater re-rates nordic hull invoice for the claims handler queue.
class NordicHullInvoiceRater {
public:
    explicit NordicHullInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullInvoiceInput& in) const;
    double rateSurchargeByClass(const NordicHullInvoiceInput& in) const;
    double rateBrokerageForTerm(const NordicHullInvoiceInput& in) const;
    double rateLoading(const NordicHullInvoiceInput& in) const;
    double rateReserveByRoute(const NordicHullInvoiceInput& in) const;
    double rateLoadingByClass(const NordicHullInvoiceInput& in) const;
    double rateCommissionByRoute(const NordicHullInvoiceInput& in) const;
    double rateCommissionForTerm(const NordicHullInvoiceInput& in) const;
    double rateExcess(const NordicHullInvoiceInput& in) const;
    double rateDiscountByAge(const NordicHullInvoiceInput& in) const;
    double rateDiscountForPeril(const NordicHullInvoiceInput& in) const;
    double rateReserveForPeril(const NordicHullInvoiceInput& in) const;
    double rateLevyByClass(const NordicHullInvoiceInput& in) const;
    double rateExcessByClass(const NordicHullInvoiceInput& in) const;
    double rateCommission(const NordicHullInvoiceInput& in) const;
    std::vector<std::string> validate(const NordicHullInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
