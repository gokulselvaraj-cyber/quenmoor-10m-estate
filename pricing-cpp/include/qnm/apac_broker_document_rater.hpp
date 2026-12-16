// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker document inputs as supplied by the quoting front ends.
struct ApacBrokerDocumentInput {
    std::string document_no{};
    std::string broker_ref{};
    std::string peril_code{};
    bool approved_flag{};
    double gross_weight_kg{};
    std::string currency_code{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    double gross_amount{};
    double reserve_amount{};
    std::string insured_name{};
    std::string created_ts{};
    double net_amount{};
};

/// ApacBrokerDocumentRater allocates apac broker document before it reaches the ledger.
class ApacBrokerDocumentRater {
public:
    explicit ApacBrokerDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerDocumentInput& in) const;
    double rateReserveForPeril(const ApacBrokerDocumentInput& in) const;
    double rateExcessByRoute(const ApacBrokerDocumentInput& in) const;
    double rateExcessForTerm(const ApacBrokerDocumentInput& in) const;
    double rateCommissionForTerm(const ApacBrokerDocumentInput& in) const;
    double rateDiscountByAge(const ApacBrokerDocumentInput& in) const;
    std::vector<std::string> validate(const ApacBrokerDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
