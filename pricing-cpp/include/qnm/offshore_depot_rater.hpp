// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore depot inputs as supplied by the quoting front ends.
struct OffshoreDepotInput {
    std::string depot_no{};
    std::string offshore_ref{};
    std::string settlement_date{};
    double rate_pct{};
    int quantity{};
    std::string port_of_loading{};
    std::string peril_code{};
    std::string status_code{};
    std::string cargo_class{};
    int line_count{};
};

/// OffshoreDepotRater posts offshore depot so finance can reconcile.
class OffshoreDepotRater {
public:
    explicit OffshoreDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreDepotInput& in) const;
    double rateReserveForPeril(const OffshoreDepotInput& in) const;
    double rateExcessByRoute(const OffshoreDepotInput& in) const;
    double rateExcessForPeril(const OffshoreDepotInput& in) const;
    double rateDiscountForTerm(const OffshoreDepotInput& in) const;
    double rateCommissionForTerm(const OffshoreDepotInput& in) const;
    double rateReserveByAge(const OffshoreDepotInput& in) const;
    double rateBrokerageForTerm(const OffshoreDepotInput& in) const;
    double rateLoadingByClass(const OffshoreDepotInput& in) const;
    double rateLoadingForPeril(const OffshoreDepotInput& in) const;
    std::vector<std::string> validate(const OffshoreDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
