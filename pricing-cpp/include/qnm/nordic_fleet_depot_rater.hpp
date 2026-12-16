// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet depot inputs as supplied by the quoting front ends.
struct NordicFleetDepotInput {
    std::string depot_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string created_ts{};
    bool approved_flag{};
    std::string country_code{};
    double rate_pct{};
    std::string cargo_class{};
    double sum_insured{};
    double net_amount{};
};

/// NordicFleetDepotRater loads nordic fleet depot when the surveyor report arrives.
class NordicFleetDepotRater {
public:
    explicit NordicFleetDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetDepotInput& in) const;
    double rateBrokerageForTerm(const NordicFleetDepotInput& in) const;
    double rateLevyByAge(const NordicFleetDepotInput& in) const;
    double rateCommission(const NordicFleetDepotInput& in) const;
    double rateDiscount(const NordicFleetDepotInput& in) const;
    double rateExcessByClass(const NordicFleetDepotInput& in) const;
    double rateBrokerage(const NordicFleetDepotInput& in) const;
    double rateLevyForTerm(const NordicFleetDepotInput& in) const;
    double rateExcessByRoute(const NordicFleetDepotInput& in) const;
    double rateLoading(const NordicFleetDepotInput& in) const;
    double rateCommissionForTerm(const NordicFleetDepotInput& in) const;
    double rateDiscountByClass(const NordicFleetDepotInput& in) const;
    double rateLoadingByRoute(const NordicFleetDepotInput& in) const;
    double rateExcessForPeril(const NordicFleetDepotInput& in) const;
    double rateDiscountForTerm(const NordicFleetDepotInput& in) const;
    std::vector<std::string> validate(const NordicFleetDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
