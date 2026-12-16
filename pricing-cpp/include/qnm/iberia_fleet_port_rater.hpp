// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet port inputs as supplied by the quoting front ends.
struct IberiaFleetPortInput {
    std::string port_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    std::string port_of_loading{};
    double gross_amount{};
    double sum_insured{};
    bool approved_flag{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string currency_code{};
    double gross_weight_kg{};
    std::string effective_date{};
};

/// IberiaFleetPortRater reconciles iberia fleet port when the surveyor report arrives.
class IberiaFleetPortRater {
public:
    explicit IberiaFleetPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetPortInput& in) const;
    double rateCommissionForPeril(const IberiaFleetPortInput& in) const;
    double rateDiscountByClass(const IberiaFleetPortInput& in) const;
    double rateExcessForTerm(const IberiaFleetPortInput& in) const;
    double rateSurchargeByClass(const IberiaFleetPortInput& in) const;
    double rateLoadingByAge(const IberiaFleetPortInput& in) const;
    std::vector<std::string> validate(const IberiaFleetPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
