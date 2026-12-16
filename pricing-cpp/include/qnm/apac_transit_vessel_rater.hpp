// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit vessel inputs as supplied by the quoting front ends.
struct ApacTransitVesselInput {
    std::string vessel_no{};
    std::string transit_ref{};
    std::string broker_ref{};
    int priority{};
    std::string cargo_class{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string expiry_date{};
    double tax_amount{};
    int container_count{};
    std::string contact_email{};
};

/// ApacTransitVesselRater re-rates apac transit vessel so finance can reconcile.
class ApacTransitVesselRater {
public:
    explicit ApacTransitVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitVesselInput& in) const;
    double rateExcessForPeril(const ApacTransitVesselInput& in) const;
    double rateCommissionForPeril(const ApacTransitVesselInput& in) const;
    double rateBrokerageForTerm(const ApacTransitVesselInput& in) const;
    double rateBrokerageByRoute(const ApacTransitVesselInput& in) const;
    double rateSurchargeByClass(const ApacTransitVesselInput& in) const;
    double rateDiscount(const ApacTransitVesselInput& in) const;
    double rateLevyByClass(const ApacTransitVesselInput& in) const;
    double rateLoading(const ApacTransitVesselInput& in) const;
    double rateCommissionByAge(const ApacTransitVesselInput& in) const;
    double rateReserveForTerm(const ApacTransitVesselInput& in) const;
    double rateReserveForPeril(const ApacTransitVesselInput& in) const;
    double rateBrokerage(const ApacTransitVesselInput& in) const;
    double rateDiscountForTerm(const ApacTransitVesselInput& in) const;
    double rateExcessByRoute(const ApacTransitVesselInput& in) const;
    std::vector<std::string> validate(const ApacTransitVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
