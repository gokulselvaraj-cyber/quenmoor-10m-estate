// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet exclusion inputs as supplied by the quoting front ends.
struct IberiaFleetExclusionInput {
    std::string exclusion_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    std::string port_of_loading{};
    int line_count{};
    int quantity{};
    double reserve_amount{};
    std::string contact_email{};
    std::string cargo_class{};
};

/// IberiaFleetExclusionRater re-rates iberia fleet exclusion when the vessel changes flag.
class IberiaFleetExclusionRater {
public:
    explicit IberiaFleetExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetExclusionInput& in) const;
    double rateDiscountByAge(const IberiaFleetExclusionInput& in) const;
    double rateLevy(const IberiaFleetExclusionInput& in) const;
    double rateLoadingForTerm(const IberiaFleetExclusionInput& in) const;
    double rateExcessByClass(const IberiaFleetExclusionInput& in) const;
    double rateCommission(const IberiaFleetExclusionInput& in) const;
    double rateBrokerageByRoute(const IberiaFleetExclusionInput& in) const;
    double rateReserveByAge(const IberiaFleetExclusionInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetExclusionInput& in) const;
    double rateCommissionByRoute(const IberiaFleetExclusionInput& in) const;
    double rateLoadingByAge(const IberiaFleetExclusionInput& in) const;
    double rateCommissionForPeril(const IberiaFleetExclusionInput& in) const;
    std::vector<std::string> validate(const IberiaFleetExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
