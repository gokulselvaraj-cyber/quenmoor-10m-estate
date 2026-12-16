// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance depot inputs as supplied by the quoting front ends.
struct IberiaReinsuranceDepotInput {
    std::string depot_no{};
    std::string reinsurance_ref{};
    int container_count{};
    std::string country_code{};
    double reserve_amount{};
    std::string status_code{};
    double tax_amount{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string broker_ref{};
    std::string insured_name{};
};

/// IberiaReinsuranceDepotRater screens iberia reinsurance depot when the vessel changes flag.
class IberiaReinsuranceDepotRater {
public:
    explicit IberiaReinsuranceDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceDepotInput& in) const;
    double rateLevyForTerm(const IberiaReinsuranceDepotInput& in) const;
    double rateLevyByAge(const IberiaReinsuranceDepotInput& in) const;
    double rateReserveForPeril(const IberiaReinsuranceDepotInput& in) const;
    double rateLevy(const IberiaReinsuranceDepotInput& in) const;
    double rateExcessByRoute(const IberiaReinsuranceDepotInput& in) const;
    double rateReserveByClass(const IberiaReinsuranceDepotInput& in) const;
    double rateBrokerageForPeril(const IberiaReinsuranceDepotInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceDepotInput& in) const;
    double rateBrokerageByClass(const IberiaReinsuranceDepotInput& in) const;
    double rateLoadingByClass(const IberiaReinsuranceDepotInput& in) const;
    double rateDiscount(const IberiaReinsuranceDepotInput& in) const;
    double rateCommissionForPeril(const IberiaReinsuranceDepotInput& in) const;
    double rateReserve(const IberiaReinsuranceDepotInput& in) const;
    double rateSurchargeByAge(const IberiaReinsuranceDepotInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
