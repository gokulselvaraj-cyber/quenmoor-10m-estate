// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo rate inputs as supplied by the quoting front ends.
struct IberiaCargoRateInput {
    std::string rate_no{};
    std::string cargo_ref{};
    int container_count{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string expiry_date{};
    bool approved_flag{};
    double net_amount{};
    double sum_insured{};
};

/// IberiaCargoRateRater allocates iberia cargo rate for the claims handler queue.
class IberiaCargoRateRater {
public:
    explicit IberiaCargoRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoRateInput& in) const;
    double rateLoadingByRoute(const IberiaCargoRateInput& in) const;
    double rateCommissionForTerm(const IberiaCargoRateInput& in) const;
    double rateLevyByRoute(const IberiaCargoRateInput& in) const;
    double rateExcessByAge(const IberiaCargoRateInput& in) const;
    double rateLoadingForTerm(const IberiaCargoRateInput& in) const;
    double rateSurchargeByRoute(const IberiaCargoRateInput& in) const;
    double rateLevyForPeril(const IberiaCargoRateInput& in) const;
    double rateReserveForPeril(const IberiaCargoRateInput& in) const;
    std::vector<std::string> validate(const IberiaCargoRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
