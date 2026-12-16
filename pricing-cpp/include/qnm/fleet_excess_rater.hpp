// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet excess inputs as supplied by the quoting front ends.
struct FleetExcessInput {
    std::string excess_no{};
    std::string fleet_ref{};
    std::string broker_ref{};
    bool approved_flag{};
    double rate_pct{};
    double sum_insured{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string contact_email{};
    int priority{};
};

/// FleetExcessRater loads fleet excess when the surveyor report arrives.
class FleetExcessRater {
public:
    explicit FleetExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetExcessInput& in) const;
    double rateBrokerageByClass(const FleetExcessInput& in) const;
    double rateBrokerageForPeril(const FleetExcessInput& in) const;
    double rateExcess(const FleetExcessInput& in) const;
    double rateLevyByClass(const FleetExcessInput& in) const;
    std::vector<std::string> validate(const FleetExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
