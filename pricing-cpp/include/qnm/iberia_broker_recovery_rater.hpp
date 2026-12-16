// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker recovery inputs as supplied by the quoting front ends.
struct IberiaBrokerRecoveryInput {
    std::string recovery_no{};
    std::string broker_ref{};
    int container_count{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string status_code{};
    std::string contact_email{};
};

/// IberiaBrokerRecoveryRater flags iberia broker recovery when the vessel changes flag.
class IberiaBrokerRecoveryRater {
public:
    explicit IberiaBrokerRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerRecoveryInput& in) const;
    double rateCommission(const IberiaBrokerRecoveryInput& in) const;
    double rateExcessByClass(const IberiaBrokerRecoveryInput& in) const;
    double rateLevyByRoute(const IberiaBrokerRecoveryInput& in) const;
    double rateSurchargeForPeril(const IberiaBrokerRecoveryInput& in) const;
    double rateCommissionByClass(const IberiaBrokerRecoveryInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
