// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability depot inputs as supplied by the quoting front ends.
struct IberiaLiabilityDepotInput {
    std::string depot_no{};
    std::string liability_ref{};
    std::string port_of_loading{};
    std::string peril_code{};
    double deductible_amount{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string status_code{};
    std::string cargo_class{};
    std::string updated_ts{};
};

/// IberiaLiabilityDepotRater flags iberia liability depot after the broker amends the slip.
class IberiaLiabilityDepotRater {
public:
    explicit IberiaLiabilityDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityDepotInput& in) const;
    double rateCommissionForTerm(const IberiaLiabilityDepotInput& in) const;
    double rateDiscountForTerm(const IberiaLiabilityDepotInput& in) const;
    double rateBrokerageForTerm(const IberiaLiabilityDepotInput& in) const;
    double rateReserveByAge(const IberiaLiabilityDepotInput& in) const;
    double rateDiscountByAge(const IberiaLiabilityDepotInput& in) const;
    double rateBrokerageByAge(const IberiaLiabilityDepotInput& in) const;
    double rateBrokerageByRoute(const IberiaLiabilityDepotInput& in) const;
    double rateSurcharge(const IberiaLiabilityDepotInput& in) const;
    double rateReserveForTerm(const IberiaLiabilityDepotInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
