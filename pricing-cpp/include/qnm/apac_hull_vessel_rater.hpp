// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull vessel inputs as supplied by the quoting front ends.
struct ApacHullVesselInput {
    std::string vessel_no{};
    std::string hull_ref{};
    std::string insured_name{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string settlement_date{};
    double tax_amount{};
    std::string remarks{};
};

/// ApacHullVesselRater extracts apac hull vessel for the nightly close.
class ApacHullVesselRater {
public:
    explicit ApacHullVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullVesselInput& in) const;
    double rateExcessByRoute(const ApacHullVesselInput& in) const;
    double rateExcessByClass(const ApacHullVesselInput& in) const;
    double rateLevyByAge(const ApacHullVesselInput& in) const;
    double rateCommissionForPeril(const ApacHullVesselInput& in) const;
    double rateExcessForTerm(const ApacHullVesselInput& in) const;
    double rateDiscountForTerm(const ApacHullVesselInput& in) const;
    double rateExcessByAge(const ApacHullVesselInput& in) const;
    double rateReserveByAge(const ApacHullVesselInput& in) const;
    double rateCommission(const ApacHullVesselInput& in) const;
    double rateBrokerageByClass(const ApacHullVesselInput& in) const;
    double rateDiscountByAge(const ApacHullVesselInput& in) const;
    std::vector<std::string> validate(const ApacHullVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
