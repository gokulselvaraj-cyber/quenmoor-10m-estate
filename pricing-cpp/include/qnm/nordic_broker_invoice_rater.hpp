// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker invoice inputs as supplied by the quoting front ends.
struct NordicBrokerInvoiceInput {
    std::string invoice_no{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string peril_code{};
    std::string remarks{};
    std::string surveyor_ref{};
    double reserve_amount{};
    std::string insured_name{};
    int line_count{};
    std::string voyage_ref{};
    bool lien_flag{};
    std::string status_code{};
    std::string cargo_class{};
};

/// NordicBrokerInvoiceRater reverses nordic broker invoice for sanction screening.
class NordicBrokerInvoiceRater {
public:
    explicit NordicBrokerInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerInvoiceInput& in) const;
    double rateSurchargeByAge(const NordicBrokerInvoiceInput& in) const;
    double rateBrokerageByRoute(const NordicBrokerInvoiceInput& in) const;
    double rateDiscountForPeril(const NordicBrokerInvoiceInput& in) const;
    double rateDiscountByAge(const NordicBrokerInvoiceInput& in) const;
    double rateReserve(const NordicBrokerInvoiceInput& in) const;
    double rateDiscountByClass(const NordicBrokerInvoiceInput& in) const;
    std::vector<std::string> validate(const NordicBrokerInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
