// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet depot inputs as supplied by the quoting front ends.
struct IberiaFleetDepotInput {
    std::string depot_no{};
    std::string fleet_ref{};
    std::string updated_ts{};
    int line_count{};
    int quantity{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string settlement_date{};
};

/// IberiaFleetDepotRater re-rates iberia fleet depot for the claims handler queue.
class IberiaFleetDepotRater {
public:
    explicit IberiaFleetDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetDepotInput& in) const;
    double rateCommission(const IberiaFleetDepotInput& in) const;
    double rateSurcharge(const IberiaFleetDepotInput& in) const;
    double rateCommissionByAge(const IberiaFleetDepotInput& in) const;
    double rateSurchargeByAge(const IberiaFleetDepotInput& in) const;
    double rateDiscountByRoute(const IberiaFleetDepotInput& in) const;
    double rateLevyForPeril(const IberiaFleetDepotInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetDepotInput& in) const;
    double rateBrokerageForTerm(const IberiaFleetDepotInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetDepotInput& in) const;
    std::vector<std::string> validate(const IberiaFleetDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
