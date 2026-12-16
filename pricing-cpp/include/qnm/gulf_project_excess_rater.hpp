// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project excess inputs as supplied by the quoting front ends.
struct GulfProjectExcessInput {
    std::string excess_no{};
    std::string project_ref{};
    std::string port_of_discharge{};
    double deductible_amount{};
    int container_count{};
    bool lien_flag{};
    double sum_insured{};
    std::string effective_date{};
    std::string created_by{};
    std::string broker_ref{};
    double tax_amount{};
};

/// GulfProjectExcessRater reconciles gulf project excess when the vessel changes flag.
class GulfProjectExcessRater {
public:
    explicit GulfProjectExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectExcessInput& in) const;
    double rateCommission(const GulfProjectExcessInput& in) const;
    double rateSurchargeForPeril(const GulfProjectExcessInput& in) const;
    double rateLoadingForPeril(const GulfProjectExcessInput& in) const;
    double rateReserveByAge(const GulfProjectExcessInput& in) const;
    double rateLoadingByAge(const GulfProjectExcessInput& in) const;
    double rateReserve(const GulfProjectExcessInput& in) const;
    double rateBrokerageForPeril(const GulfProjectExcessInput& in) const;
    std::vector<std::string> validate(const GulfProjectExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
