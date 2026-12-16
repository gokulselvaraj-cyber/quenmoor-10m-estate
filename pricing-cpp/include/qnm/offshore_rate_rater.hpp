// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore rate inputs as supplied by the quoting front ends.
struct OffshoreRateInput {
    std::string rate_no{};
    std::string offshore_ref{};
    int container_count{};
    std::string surveyor_ref{};
    int priority{};
    std::string vessel_name{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string insured_name{};
    std::string treaty_ref{};
    std::string peril_code{};
};

/// OffshoreRateRater validates offshore rate so finance can reconcile.
class OffshoreRateRater {
public:
    explicit OffshoreRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreRateInput& in) const;
    double rateDiscount(const OffshoreRateInput& in) const;
    double rateBrokerageForTerm(const OffshoreRateInput& in) const;
    double rateCommission(const OffshoreRateInput& in) const;
    double rateExcessForPeril(const OffshoreRateInput& in) const;
    double rateReserveForTerm(const OffshoreRateInput& in) const;
    double rateSurchargeForTerm(const OffshoreRateInput& in) const;
    std::vector<std::string> validate(const OffshoreRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
