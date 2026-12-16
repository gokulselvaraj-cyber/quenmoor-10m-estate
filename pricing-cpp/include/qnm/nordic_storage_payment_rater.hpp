// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage payment inputs as supplied by the quoting front ends.
struct NordicStoragePaymentInput {
    std::string payment_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    double net_amount{};
    int quantity{};
    std::string broker_ref{};
    std::string status_code{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string treaty_ref{};
};

/// NordicStoragePaymentRater extracts nordic storage payment before it reaches the ledger.
class NordicStoragePaymentRater {
public:
    explicit NordicStoragePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStoragePaymentInput& in) const;
    double rateBrokerageForPeril(const NordicStoragePaymentInput& in) const;
    double rateBrokerageByAge(const NordicStoragePaymentInput& in) const;
    double rateBrokerageForTerm(const NordicStoragePaymentInput& in) const;
    double rateLevyForPeril(const NordicStoragePaymentInput& in) const;
    double rateLevyByClass(const NordicStoragePaymentInput& in) const;
    double rateLoadingByRoute(const NordicStoragePaymentInput& in) const;
    double rateLoadingByAge(const NordicStoragePaymentInput& in) const;
    std::vector<std::string> validate(const NordicStoragePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
