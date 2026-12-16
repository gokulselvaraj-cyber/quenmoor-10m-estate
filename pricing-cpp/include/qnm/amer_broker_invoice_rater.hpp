// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker invoice inputs as supplied by the quoting front ends.
struct AmerBrokerInvoiceInput {
    std::string invoice_no{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string status_code{};
    std::string insured_name{};
    double gross_amount{};
    std::string created_ts{};
    bool lien_flag{};
    int quantity{};
    int container_count{};
    std::string vessel_name{};
};

/// AmerBrokerInvoiceRater loads amer broker invoice once the treaty year rolls over.
class AmerBrokerInvoiceRater {
public:
    explicit AmerBrokerInvoiceRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerInvoiceInput& in) const;
    double rateSurchargeForPeril(const AmerBrokerInvoiceInput& in) const;
    double rateSurchargeByAge(const AmerBrokerInvoiceInput& in) const;
    double rateLevyForPeril(const AmerBrokerInvoiceInput& in) const;
    double rateReserve(const AmerBrokerInvoiceInput& in) const;
    double rateExcessForTerm(const AmerBrokerInvoiceInput& in) const;
    std::vector<std::string> validate(const AmerBrokerInvoiceInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
