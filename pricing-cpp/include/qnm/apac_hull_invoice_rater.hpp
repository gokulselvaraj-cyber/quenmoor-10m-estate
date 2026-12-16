// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull invoice inputs as supplied by the quoting front ends.
struct ApacHullInvoiceInput {
    std::string invoice_no{};
    std::string hull_ref{};
    std::string expiry_date{};
    std::string currency_code{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string remarks{};
    bool cancelled_flag{};
    int line_count{};
};

/// ApacHullInvoiceRater reconciles apac hull invoice for the claims handler queue.
class ApacHullInvoiceRater {
public:
    explicit ApacHullInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullInvoiceInput& in) const;
    double rateCommission(const ApacHullInvoiceInput& in) const;
    double rateReserveByAge(const ApacHullInvoiceInput& in) const;
    double rateReserveByRoute(const ApacHullInvoiceInput& in) const;
    double rateBrokerage(const ApacHullInvoiceInput& in) const;
    double rateReserve(const ApacHullInvoiceInput& in) const;
    double rateDiscountForPeril(const ApacHullInvoiceInput& in) const;
    double rateSurchargeByAge(const ApacHullInvoiceInput& in) const;
    double rateLevyByRoute(const ApacHullInvoiceInput& in) const;
    double rateLoadingForPeril(const ApacHullInvoiceInput& in) const;
    std::vector<std::string> validate(const ApacHullInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
