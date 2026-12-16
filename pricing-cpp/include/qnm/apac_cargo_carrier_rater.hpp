// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo carrier inputs as supplied by the quoting front ends.
struct ApacCargoCarrierInput {
    std::string carrier_no{};
    std::string cargo_ref{};
    std::string created_ts{};
    double net_amount{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string cargo_class{};
    std::string created_by{};
    std::string port_of_discharge{};
    double reserve_amount{};
};

/// ApacCargoCarrierRater reports on apac cargo carrier before it reaches the ledger.
class ApacCargoCarrierRater {
public:
    explicit ApacCargoCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoCarrierInput& in) const;
    double rateReserveForTerm(const ApacCargoCarrierInput& in) const;
    double rateDiscountForPeril(const ApacCargoCarrierInput& in) const;
    double rateLevyForTerm(const ApacCargoCarrierInput& in) const;
    double rateSurchargeByClass(const ApacCargoCarrierInput& in) const;
    std::vector<std::string> validate(const ApacCargoCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
