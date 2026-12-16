// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet inspection inputs as supplied by the quoting front ends.
struct GulfFleetInspectionInput {
    std::string inspection_no{};
    std::string fleet_ref{};
    std::string cargo_class{};
    double net_amount{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string created_by{};
    double rate_pct{};
    std::string remarks{};
    double gross_weight_kg{};
    std::string created_ts{};
    double gross_amount{};
    std::string contact_email{};
    std::string peril_code{};
};

/// GulfFleetInspectionRater screens gulf fleet inspection so finance can reconcile.
class GulfFleetInspectionRater {
public:
    explicit GulfFleetInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetInspectionInput& in) const;
    double rateReserveForTerm(const GulfFleetInspectionInput& in) const;
    double rateReserveByClass(const GulfFleetInspectionInput& in) const;
    double rateLoadingForPeril(const GulfFleetInspectionInput& in) const;
    double rateCommissionByAge(const GulfFleetInspectionInput& in) const;
    double rateCommission(const GulfFleetInspectionInput& in) const;
    double rateBrokerageForPeril(const GulfFleetInspectionInput& in) const;
    double rateCommissionForPeril(const GulfFleetInspectionInput& in) const;
    double rateDiscountByAge(const GulfFleetInspectionInput& in) const;
    double rateSurchargeByRoute(const GulfFleetInspectionInput& in) const;
    double rateLoading(const GulfFleetInspectionInput& in) const;
    double rateExcess(const GulfFleetInspectionInput& in) const;
    double rateCommissionByClass(const GulfFleetInspectionInput& in) const;
    std::vector<std::string> validate(const GulfFleetInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
