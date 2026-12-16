// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore reserve inputs as supplied by the quoting front ends.
struct IberiaOffshoreReserveInput {
    std::string reserve_no{};
    std::string offshore_ref{};
    double gross_weight_kg{};
    double reserve_amount{};
    int container_count{};
    bool cancelled_flag{};
    std::string remarks{};
    int priority{};
    std::string effective_date{};
    double rate_pct{};
};

/// IberiaOffshoreReserveRater reconciles iberia offshore reserve when the vessel changes flag.
class IberiaOffshoreReserveRater {
public:
    explicit IberiaOffshoreReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreReserveInput& in) const;
    double rateCommissionByRoute(const IberiaOffshoreReserveInput& in) const;
    double rateReserveForTerm(const IberiaOffshoreReserveInput& in) const;
    double rateSurchargeByAge(const IberiaOffshoreReserveInput& in) const;
    double rateCommissionForPeril(const IberiaOffshoreReserveInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
