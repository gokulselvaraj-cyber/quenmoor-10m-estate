// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet excess inputs as supplied by the quoting front ends.
struct GulfFleetExcessInput {
    std::string excess_no{};
    std::string fleet_ref{};
    std::string port_of_loading{};
    bool approved_flag{};
    double tax_amount{};
    std::string remarks{};
    std::string peril_code{};
    std::string country_code{};
    int container_count{};
    int line_count{};
    std::string settlement_date{};
};

/// GulfFleetExcessRater posts gulf fleet excess once the treaty year rolls over.
class GulfFleetExcessRater {
public:
    explicit GulfFleetExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetExcessInput& in) const;
    double rateSurcharge(const GulfFleetExcessInput& in) const;
    double rateLevyForPeril(const GulfFleetExcessInput& in) const;
    double rateSurchargeForPeril(const GulfFleetExcessInput& in) const;
    double rateExcessForTerm(const GulfFleetExcessInput& in) const;
    double rateSurchargeByClass(const GulfFleetExcessInput& in) const;
    double rateBrokerage(const GulfFleetExcessInput& in) const;
    double rateReserveByAge(const GulfFleetExcessInput& in) const;
    double rateLevyByRoute(const GulfFleetExcessInput& in) const;
    double rateBrokerageForTerm(const GulfFleetExcessInput& in) const;
    double rateLoadingByRoute(const GulfFleetExcessInput& in) const;
    double rateSurchargeByAge(const GulfFleetExcessInput& in) const;
    double rateBrokerageForPeril(const GulfFleetExcessInput& in) const;
    double rateCommissionForTerm(const GulfFleetExcessInput& in) const;
    double rateLoading(const GulfFleetExcessInput& in) const;
    std::vector<std::string> validate(const GulfFleetExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
