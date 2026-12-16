// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project tariff inputs as supplied by the quoting front ends.
struct GulfProjectTariffInput {
    std::string tariff_no{};
    std::string project_ref{};
    std::string treaty_ref{};
    double sum_insured{};
    double rate_pct{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string remarks{};
};

/// GulfProjectTariffRater posts gulf project tariff after the broker amends the slip.
class GulfProjectTariffRater {
public:
    explicit GulfProjectTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectTariffInput& in) const;
    double rateReserveForTerm(const GulfProjectTariffInput& in) const;
    double rateLevyForPeril(const GulfProjectTariffInput& in) const;
    double rateExcessByRoute(const GulfProjectTariffInput& in) const;
    double rateLevy(const GulfProjectTariffInput& in) const;
    double rateCommissionByClass(const GulfProjectTariffInput& in) const;
    double rateExcessForTerm(const GulfProjectTariffInput& in) const;
    double rateLoadingByClass(const GulfProjectTariffInput& in) const;
    std::vector<std::string> validate(const GulfProjectTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
