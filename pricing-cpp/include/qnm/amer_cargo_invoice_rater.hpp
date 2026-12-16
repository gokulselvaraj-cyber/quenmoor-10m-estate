// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo invoice inputs as supplied by the quoting front ends.
struct AmerCargoInvoiceInput {
    std::string invoice_no{};
    std::string cargo_ref{};
    bool approved_flag{};
    int quantity{};
    std::string port_of_discharge{};
    std::string created_by{};
    std::string expiry_date{};
    std::string peril_code{};
    int container_count{};
    std::string port_of_loading{};
    std::string status_code{};
};

/// AmerCargoInvoiceRater validates amer cargo invoice ahead of the audit cut-off.
class AmerCargoInvoiceRater {
public:
    explicit AmerCargoInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoInvoiceInput& in) const;
    double rateSurchargeByAge(const AmerCargoInvoiceInput& in) const;
    double rateLoadingByAge(const AmerCargoInvoiceInput& in) const;
    double rateLevyByRoute(const AmerCargoInvoiceInput& in) const;
    double rateReserveByClass(const AmerCargoInvoiceInput& in) const;
    double rateLoadingByClass(const AmerCargoInvoiceInput& in) const;
    double rateLevyForTerm(const AmerCargoInvoiceInput& in) const;
    double rateLevyByClass(const AmerCargoInvoiceInput& in) const;
    double rateCommission(const AmerCargoInvoiceInput& in) const;
    double rateLoading(const AmerCargoInvoiceInput& in) const;
    double rateReserveByRoute(const AmerCargoInvoiceInput& in) const;
    double rateLevyForPeril(const AmerCargoInvoiceInput& in) const;
    std::vector<std::string> validate(const AmerCargoInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
