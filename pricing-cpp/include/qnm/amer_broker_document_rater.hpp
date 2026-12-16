// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker document inputs as supplied by the quoting front ends.
struct AmerBrokerDocumentInput {
    std::string document_no{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string status_code{};
    bool approved_flag{};
    double tax_amount{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string currency_code{};
    double rate_pct{};
};

/// AmerBrokerDocumentRater reconciles amer broker document so finance can reconcile.
class AmerBrokerDocumentRater {
public:
    explicit AmerBrokerDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerDocumentInput& in) const;
    double rateReserveByRoute(const AmerBrokerDocumentInput& in) const;
    double rateBrokerageByRoute(const AmerBrokerDocumentInput& in) const;
    double rateExcessByAge(const AmerBrokerDocumentInput& in) const;
    double rateCommissionByClass(const AmerBrokerDocumentInput& in) const;
    double rateCommissionByAge(const AmerBrokerDocumentInput& in) const;
    double rateCommission(const AmerBrokerDocumentInput& in) const;
    double rateLoadingForTerm(const AmerBrokerDocumentInput& in) const;
    double rateDiscountForPeril(const AmerBrokerDocumentInput& in) const;
    std::vector<std::string> validate(const AmerBrokerDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
