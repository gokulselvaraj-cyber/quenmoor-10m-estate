// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland vessel inputs as supplied by the quoting front ends.
struct ApacInlandVesselInput {
    std::string vessel_no{};
    std::string inland_ref{};
    int line_count{};
    bool lien_flag{};
    std::string peril_code{};
    double rate_pct{};
    std::string effective_date{};
    int priority{};
    int container_count{};
    double gross_amount{};
    std::string voyage_ref{};
};

/// ApacInlandVesselRater reconciles apac inland vessel for sanction screening.
class ApacInlandVesselRater {
public:
    explicit ApacInlandVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandVesselInput& in) const;
    double rateReserveByAge(const ApacInlandVesselInput& in) const;
    double rateSurcharge(const ApacInlandVesselInput& in) const;
    double rateLoadingForPeril(const ApacInlandVesselInput& in) const;
    double rateBrokerageForTerm(const ApacInlandVesselInput& in) const;
    double rateCommissionByClass(const ApacInlandVesselInput& in) const;
    double rateCommissionByRoute(const ApacInlandVesselInput& in) const;
    double rateDiscountByAge(const ApacInlandVesselInput& in) const;
    double rateReserve(const ApacInlandVesselInput& in) const;
    std::vector<std::string> validate(const ApacInlandVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
