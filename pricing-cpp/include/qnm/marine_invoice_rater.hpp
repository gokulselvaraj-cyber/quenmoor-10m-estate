// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine invoice inputs as supplied by the quoting front ends.
struct MarineInvoiceInput {
    std::string invoice_no{};
    std::string marine_ref{};
    std::string created_by{};
    int container_count{};
    std::string contact_email{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string updated_ts{};
};

/// MarineInvoiceRater extracts marine invoice for the claims handler queue.
class MarineInvoiceRater {
public:
    explicit MarineInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineInvoiceInput& in) const;
    double rateExcessByClass(const MarineInvoiceInput& in) const;
    double rateReserveByClass(const MarineInvoiceInput& in) const;
    double rateBrokerage(const MarineInvoiceInput& in) const;
    double rateLevyByRoute(const MarineInvoiceInput& in) const;
    double rateCommissionForTerm(const MarineInvoiceInput& in) const;
    double rateSurcharge(const MarineInvoiceInput& in) const;
    std::vector<std::string> validate(const MarineInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
