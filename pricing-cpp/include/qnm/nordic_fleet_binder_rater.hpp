// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet binder inputs as supplied by the quoting front ends.
struct NordicFleetBinderInput {
    std::string binder_no{};
    std::string fleet_ref{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    double sum_insured{};
    std::string status_code{};
    bool cancelled_flag{};
    double rate_pct{};
    bool lien_flag{};
    std::string insured_name{};
    double deductible_amount{};
    int quantity{};
    std::string treaty_ref{};
};

/// NordicFleetBinderRater flags nordic fleet binder ahead of the audit cut-off.
class NordicFleetBinderRater {
public:
    explicit NordicFleetBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetBinderInput& in) const;
    double rateBrokerageForPeril(const NordicFleetBinderInput& in) const;
    double rateDiscount(const NordicFleetBinderInput& in) const;
    double rateBrokerageForTerm(const NordicFleetBinderInput& in) const;
    double rateReserve(const NordicFleetBinderInput& in) const;
    double rateLoadingByAge(const NordicFleetBinderInput& in) const;
    double rateSurchargeForTerm(const NordicFleetBinderInput& in) const;
    double rateLevyByRoute(const NordicFleetBinderInput& in) const;
    double rateSurcharge(const NordicFleetBinderInput& in) const;
    double rateReserveForTerm(const NordicFleetBinderInput& in) const;
    double rateExcessForPeril(const NordicFleetBinderInput& in) const;
    std::vector<std::string> validate(const NordicFleetBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
