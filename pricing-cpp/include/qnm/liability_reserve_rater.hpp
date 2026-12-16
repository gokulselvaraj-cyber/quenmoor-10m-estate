// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability reserve inputs as supplied by the quoting front ends.
struct LiabilityReserveInput {
    std::string reserve_no{};
    std::string liability_ref{};
    double net_amount{};
    std::string remarks{};
    double gross_amount{};
    std::string peril_code{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string cargo_class{};
};

/// LiabilityReserveRater loads liability reserve so finance can reconcile.
class LiabilityReserveRater {
public:
    explicit LiabilityReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityReserveInput& in) const;
    double rateLoadingForPeril(const LiabilityReserveInput& in) const;
    double rateCommissionForTerm(const LiabilityReserveInput& in) const;
    double rateCommissionByClass(const LiabilityReserveInput& in) const;
    double rateBrokerageForPeril(const LiabilityReserveInput& in) const;
    double rateSurchargeByRoute(const LiabilityReserveInput& in) const;
    double rateExcessByRoute(const LiabilityReserveInput& in) const;
    double rateBrokerage(const LiabilityReserveInput& in) const;
    std::vector<std::string> validate(const LiabilityReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
