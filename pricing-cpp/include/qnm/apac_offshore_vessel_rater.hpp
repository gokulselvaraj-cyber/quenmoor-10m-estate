// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore vessel inputs as supplied by the quoting front ends.
struct ApacOffshoreVesselInput {
    std::string vessel_no{};
    std::string offshore_ref{};
    std::string status_code{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string country_code{};
    bool cancelled_flag{};
    double net_amount{};
};

/// ApacOffshoreVesselRater flags apac offshore vessel for the monthly bordereau.
class ApacOffshoreVesselRater {
public:
    explicit ApacOffshoreVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreVesselInput& in) const;
    double rateSurchargeByClass(const ApacOffshoreVesselInput& in) const;
    double rateCommissionByClass(const ApacOffshoreVesselInput& in) const;
    double rateReserveByAge(const ApacOffshoreVesselInput& in) const;
    double rateReserveByRoute(const ApacOffshoreVesselInput& in) const;
    double rateLevyByAge(const ApacOffshoreVesselInput& in) const;
    double rateCommissionForPeril(const ApacOffshoreVesselInput& in) const;
    double rateReserveForTerm(const ApacOffshoreVesselInput& in) const;
    double rateExcess(const ApacOffshoreVesselInput& in) const;
    double rateExcessByAge(const ApacOffshoreVesselInput& in) const;
    double rateSurcharge(const ApacOffshoreVesselInput& in) const;
    double rateLevyForTerm(const ApacOffshoreVesselInput& in) const;
    double rateLevy(const ApacOffshoreVesselInput& in) const;
    double rateReserveByClass(const ApacOffshoreVesselInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
