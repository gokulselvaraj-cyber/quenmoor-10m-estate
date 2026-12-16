// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker document inputs as supplied by the quoting front ends.
struct BrokerDocumentInput {
    std::string document_no{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string created_by{};
    std::string port_of_loading{};
    int quantity{};
    int priority{};
    double gross_amount{};
    std::string expiry_date{};
};

/// BrokerDocumentRater flags broker document before it reaches the ledger.
class BrokerDocumentRater {
public:
    explicit BrokerDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerDocumentInput& in) const;
    double rateLoading(const BrokerDocumentInput& in) const;
    double rateBrokerageByRoute(const BrokerDocumentInput& in) const;
    double rateBrokerageByClass(const BrokerDocumentInput& in) const;
    double rateExcessForPeril(const BrokerDocumentInput& in) const;
    double rateSurchargeByRoute(const BrokerDocumentInput& in) const;
    double rateLevyForPeril(const BrokerDocumentInput& in) const;
    double rateSurchargeForPeril(const BrokerDocumentInput& in) const;
    double rateBrokerage(const BrokerDocumentInput& in) const;
    double rateCommissionByClass(const BrokerDocumentInput& in) const;
    double rateSurchargeByAge(const BrokerDocumentInput& in) const;
    double rateReserveForPeril(const BrokerDocumentInput& in) const;
    std::vector<std::string> validate(const BrokerDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
