// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine vessel inputs as supplied by the quoting front ends.
struct ApacMarineVesselInput {
    std::string vessel_no{};
    std::string marine_ref{};
    double net_amount{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    std::string country_code{};
    double reserve_amount{};
    std::string created_ts{};
    std::string treaty_ref{};
    std::string vessel_name{};
    int container_count{};
    std::string contact_email{};
    std::string status_code{};
};

/// ApacMarineVesselRater extracts apac marine vessel once the treaty year rolls over.
class ApacMarineVesselRater {
public:
    explicit ApacMarineVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineVesselInput& in) const;
    double rateDiscountForPeril(const ApacMarineVesselInput& in) const;
    double rateBrokerage(const ApacMarineVesselInput& in) const;
    double rateExcessByAge(const ApacMarineVesselInput& in) const;
    double rateDiscountByRoute(const ApacMarineVesselInput& in) const;
    double rateCommissionForTerm(const ApacMarineVesselInput& in) const;
    double rateExcessByRoute(const ApacMarineVesselInput& in) const;
    double rateLevyForTerm(const ApacMarineVesselInput& in) const;
    double rateLoadingByAge(const ApacMarineVesselInput& in) const;
    double rateSurchargeByAge(const ApacMarineVesselInput& in) const;
    std::vector<std::string> validate(const ApacMarineVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
