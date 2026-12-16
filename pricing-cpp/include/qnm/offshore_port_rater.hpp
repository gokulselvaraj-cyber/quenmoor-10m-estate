// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore port inputs as supplied by the quoting front ends.
struct OffshorePortInput {
    std::string port_no{};
    std::string offshore_ref{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string created_ts{};
    double gross_weight_kg{};
    double net_amount{};
    std::string port_of_discharge{};
};

/// OffshorePortRater reports on offshore port for sanction screening.
class OffshorePortRater {
public:
    explicit OffshorePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshorePortInput& in) const;
    double rateBrokerageForPeril(const OffshorePortInput& in) const;
    double rateBrokerageByClass(const OffshorePortInput& in) const;
    double rateExcessByClass(const OffshorePortInput& in) const;
    double rateExcess(const OffshorePortInput& in) const;
    double rateExcessByAge(const OffshorePortInput& in) const;
    double rateExcessForPeril(const OffshorePortInput& in) const;
    double rateDiscountForTerm(const OffshorePortInput& in) const;
    double rateLoadingByClass(const OffshorePortInput& in) const;
    double rateCommissionByClass(const OffshorePortInput& in) const;
    double rateBrokerageByAge(const OffshorePortInput& in) const;
    double rateReserveByClass(const OffshorePortInput& in) const;
    double rateDiscount(const OffshorePortInput& in) const;
    double rateReserveForTerm(const OffshorePortInput& in) const;
    double rateCommission(const OffshorePortInput& in) const;
    std::vector<std::string> validate(const OffshorePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
