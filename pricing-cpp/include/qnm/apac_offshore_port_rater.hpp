// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore port inputs as supplied by the quoting front ends.
struct ApacOffshorePortInput {
    std::string port_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    int container_count{};
    std::string peril_code{};
    bool cancelled_flag{};
    int priority{};
    std::string country_code{};
    double net_amount{};
};

/// ApacOffshorePortRater extracts apac offshore port before it reaches the ledger.
class ApacOffshorePortRater {
public:
    explicit ApacOffshorePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshorePortInput& in) const;
    double rateSurchargeByAge(const ApacOffshorePortInput& in) const;
    double rateCommissionByAge(const ApacOffshorePortInput& in) const;
    double rateLevyForTerm(const ApacOffshorePortInput& in) const;
    double rateBrokerageForPeril(const ApacOffshorePortInput& in) const;
    double rateExcess(const ApacOffshorePortInput& in) const;
    std::vector<std::string> validate(const ApacOffshorePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
