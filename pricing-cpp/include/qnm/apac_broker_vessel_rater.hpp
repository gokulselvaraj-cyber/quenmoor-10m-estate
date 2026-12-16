// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker vessel inputs as supplied by the quoting front ends.
struct ApacBrokerVesselInput {
    std::string vessel_no{};
    std::string broker_ref{};
    std::string status_code{};
    std::string insured_name{};
    int container_count{};
    int priority{};
    std::string updated_ts{};
    std::string treaty_ref{};
    std::string vessel_name{};
    std::string remarks{};
    double gross_weight_kg{};
    double gross_amount{};
    double deductible_amount{};
    bool lien_flag{};
};

/// ApacBrokerVesselRater approves apac broker vessel for the nightly close.
class ApacBrokerVesselRater {
public:
    explicit ApacBrokerVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerVesselInput& in) const;
    double rateDiscountByClass(const ApacBrokerVesselInput& in) const;
    double rateCommissionByRoute(const ApacBrokerVesselInput& in) const;
    double rateSurchargeForPeril(const ApacBrokerVesselInput& in) const;
    double rateLevyForPeril(const ApacBrokerVesselInput& in) const;
    double rateReserveByAge(const ApacBrokerVesselInput& in) const;
    double rateLoadingForPeril(const ApacBrokerVesselInput& in) const;
    double rateDiscountForTerm(const ApacBrokerVesselInput& in) const;
    double rateSurchargeForTerm(const ApacBrokerVesselInput& in) const;
    double rateBrokerageByRoute(const ApacBrokerVesselInput& in) const;
    double rateLevyByClass(const ApacBrokerVesselInput& in) const;
    std::vector<std::string> validate(const ApacBrokerVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
