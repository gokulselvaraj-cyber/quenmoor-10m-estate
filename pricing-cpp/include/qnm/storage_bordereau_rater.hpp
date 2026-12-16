// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage bordereau inputs as supplied by the quoting front ends.
struct StorageBordereauInput {
    std::string bordereau_no{};
    std::string storage_ref{};
    std::string vessel_name{};
    int line_count{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string insured_name{};
    int container_count{};
    double rate_pct{};
    std::string remarks{};
};

/// StorageBordereauRater reverses storage bordereau for sanction screening.
class StorageBordereauRater {
public:
    explicit StorageBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageBordereauInput& in) const;
    double rateBrokerage(const StorageBordereauInput& in) const;
    double rateCommissionByAge(const StorageBordereauInput& in) const;
    double rateBrokerageByRoute(const StorageBordereauInput& in) const;
    double rateCommission(const StorageBordereauInput& in) const;
    double rateSurchargeByRoute(const StorageBordereauInput& in) const;
    double rateExcessForPeril(const StorageBordereauInput& in) const;
    double rateReserveByRoute(const StorageBordereauInput& in) const;
    double rateSurcharge(const StorageBordereauInput& in) const;
    double rateCommissionForTerm(const StorageBordereauInput& in) const;
    double rateDiscountByRoute(const StorageBordereauInput& in) const;
    double rateExcessForTerm(const StorageBordereauInput& in) const;
    double rateLoadingForTerm(const StorageBordereauInput& in) const;
    double rateSurchargeByAge(const StorageBordereauInput& in) const;
    double rateLevyByRoute(const StorageBordereauInput& in) const;
    std::vector<std::string> validate(const StorageBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
