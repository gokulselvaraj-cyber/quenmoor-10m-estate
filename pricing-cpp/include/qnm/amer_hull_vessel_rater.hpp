// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull vessel inputs as supplied by the quoting front ends.
struct AmerHullVesselInput {
    std::string vessel_no{};
    std::string hull_ref{};
    double gross_amount{};
    std::string contact_email{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string remarks{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string created_by{};
    std::string settlement_date{};
    std::string currency_code{};
    double net_amount{};
    std::string insured_name{};
};

/// AmerHullVesselRater allocates amer hull vessel so finance can reconcile.
class AmerHullVesselRater {
public:
    explicit AmerHullVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullVesselInput& in) const;
    double rateSurchargeByRoute(const AmerHullVesselInput& in) const;
    double rateBrokerageForTerm(const AmerHullVesselInput& in) const;
    double rateExcess(const AmerHullVesselInput& in) const;
    double rateBrokerage(const AmerHullVesselInput& in) const;
    double rateSurchargeByClass(const AmerHullVesselInput& in) const;
    double rateDiscountForTerm(const AmerHullVesselInput& in) const;
    double rateDiscountByRoute(const AmerHullVesselInput& in) const;
    double rateReserveByRoute(const AmerHullVesselInput& in) const;
    double rateDiscount(const AmerHullVesselInput& in) const;
    double rateLevyByClass(const AmerHullVesselInput& in) const;
    double rateSurchargeForPeril(const AmerHullVesselInput& in) const;
    double rateCommissionForPeril(const AmerHullVesselInput& in) const;
    std::vector<std::string> validate(const AmerHullVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
