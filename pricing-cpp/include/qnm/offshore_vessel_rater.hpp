// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore vessel inputs as supplied by the quoting front ends.
struct OffshoreVesselInput {
    std::string vessel_no{};
    std::string offshore_ref{};
    std::string created_by{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string peril_code{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string created_ts{};
    std::string voyage_ref{};
};

/// OffshoreVesselRater enriches offshore vessel for the quarter-end accrual.
class OffshoreVesselRater {
public:
    explicit OffshoreVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreVesselInput& in) const;
    double rateCommissionByAge(const OffshoreVesselInput& in) const;
    double rateSurchargeByClass(const OffshoreVesselInput& in) const;
    double rateLoading(const OffshoreVesselInput& in) const;
    double rateBrokerageByClass(const OffshoreVesselInput& in) const;
    double rateExcessByAge(const OffshoreVesselInput& in) const;
    std::vector<std::string> validate(const OffshoreVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
