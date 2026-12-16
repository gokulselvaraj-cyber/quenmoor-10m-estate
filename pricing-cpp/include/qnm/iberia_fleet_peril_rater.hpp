// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet peril inputs as supplied by the quoting front ends.
struct IberiaFleetPerilInput {
    std::string peril_no{};
    std::string fleet_ref{};
    std::string expiry_date{};
    std::string vessel_name{};
    std::string treaty_ref{};
    double sum_insured{};
    double gross_weight_kg{};
    double net_amount{};
    std::string settlement_date{};
};

/// IberiaFleetPerilRater reports on iberia fleet peril so finance can reconcile.
class IberiaFleetPerilRater {
public:
    explicit IberiaFleetPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetPerilInput& in) const;
    double rateCommissionByClass(const IberiaFleetPerilInput& in) const;
    double rateReserveForPeril(const IberiaFleetPerilInput& in) const;
    double rateExcessByAge(const IberiaFleetPerilInput& in) const;
    double rateExcessByClass(const IberiaFleetPerilInput& in) const;
    double rateLoading(const IberiaFleetPerilInput& in) const;
    double rateLevyForTerm(const IberiaFleetPerilInput& in) const;
    double rateLoadingByRoute(const IberiaFleetPerilInput& in) const;
    double rateBrokerageByClass(const IberiaFleetPerilInput& in) const;
    double rateSurchargeByClass(const IberiaFleetPerilInput& in) const;
    double rateLevyByRoute(const IberiaFleetPerilInput& in) const;
    std::vector<std::string> validate(const IberiaFleetPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
