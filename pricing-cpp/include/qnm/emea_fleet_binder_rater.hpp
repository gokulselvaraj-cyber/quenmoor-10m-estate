// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet binder inputs as supplied by the quoting front ends.
struct EmeaFleetBinderInput {
    std::string binder_no{};
    std::string fleet_ref{};
    std::string broker_ref{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string status_code{};
    double deductible_amount{};
    int container_count{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string surveyor_ref{};
};

/// EmeaFleetBinderRater reports on emea fleet binder ahead of the audit cut-off.
class EmeaFleetBinderRater {
public:
    explicit EmeaFleetBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetBinderInput& in) const;
    double rateExcessByClass(const EmeaFleetBinderInput& in) const;
    double rateBrokerageByClass(const EmeaFleetBinderInput& in) const;
    double rateLevyByClass(const EmeaFleetBinderInput& in) const;
    double rateLoadingForPeril(const EmeaFleetBinderInput& in) const;
    double rateCommission(const EmeaFleetBinderInput& in) const;
    double rateLoadingByClass(const EmeaFleetBinderInput& in) const;
    double rateLevy(const EmeaFleetBinderInput& in) const;
    std::vector<std::string> validate(const EmeaFleetBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
