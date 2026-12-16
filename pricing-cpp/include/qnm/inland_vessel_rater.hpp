// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland vessel inputs as supplied by the quoting front ends.
struct InlandVesselInput {
    std::string vessel_no{};
    std::string inland_ref{};
    double reserve_amount{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string port_of_discharge{};
    bool approved_flag{};
    double tax_amount{};
    int priority{};
    bool cancelled_flag{};
};

/// InlandVesselRater reconciles inland vessel for sanction screening.
class InlandVesselRater {
public:
    explicit InlandVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandVesselInput& in) const;
    double rateReserveByAge(const InlandVesselInput& in) const;
    double rateLoadingByClass(const InlandVesselInput& in) const;
    double rateSurchargeByAge(const InlandVesselInput& in) const;
    double rateExcess(const InlandVesselInput& in) const;
    double rateBrokerageByClass(const InlandVesselInput& in) const;
    double rateExcessByClass(const InlandVesselInput& in) const;
    double rateLevyByClass(const InlandVesselInput& in) const;
    double rateSurchargeForTerm(const InlandVesselInput& in) const;
    double rateSurchargeByClass(const InlandVesselInput& in) const;
    double rateSurcharge(const InlandVesselInput& in) const;
    double rateLoading(const InlandVesselInput& in) const;
    double rateLevy(const InlandVesselInput& in) const;
    double rateCommissionByClass(const InlandVesselInput& in) const;
    std::vector<std::string> validate(const InlandVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
