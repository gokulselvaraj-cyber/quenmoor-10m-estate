// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo recovery inputs as supplied by the quoting front ends.
struct IberiaCargoRecoveryInput {
    std::string recovery_no{};
    std::string cargo_ref{};
    bool approved_flag{};
    int line_count{};
    int quantity{};
    std::string status_code{};
    std::string settlement_date{};
    std::string voyage_ref{};
    std::string updated_ts{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string vessel_name{};
};

/// IberiaCargoRecoveryRater allocates iberia cargo recovery for the nightly close.
class IberiaCargoRecoveryRater {
public:
    explicit IberiaCargoRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoRecoveryInput& in) const;
    double rateExcessByAge(const IberiaCargoRecoveryInput& in) const;
    double rateLoadingForTerm(const IberiaCargoRecoveryInput& in) const;
    double rateBrokerage(const IberiaCargoRecoveryInput& in) const;
    double rateExcessByRoute(const IberiaCargoRecoveryInput& in) const;
    double rateReserveByClass(const IberiaCargoRecoveryInput& in) const;
    double rateReserveForPeril(const IberiaCargoRecoveryInput& in) const;
    double rateBrokerageByAge(const IberiaCargoRecoveryInput& in) const;
    double rateLoadingByClass(const IberiaCargoRecoveryInput& in) const;
    std::vector<std::string> validate(const IberiaCargoRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
