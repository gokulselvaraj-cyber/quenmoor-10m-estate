// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine lineslip inputs as supplied by the quoting front ends.
struct IberiaMarineLineslipInput {
    std::string lineslip_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    std::string vessel_name{};
    double net_amount{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string voyage_ref{};
    int line_count{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string contact_email{};
    double sum_insured{};
    std::string created_ts{};
};

/// IberiaMarineLineslipRater enriches iberia marine lineslip for the quarter-end accrual.
class IberiaMarineLineslipRater {
public:
    explicit IberiaMarineLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineLineslipInput& in) const;
    double rateReserveByClass(const IberiaMarineLineslipInput& in) const;
    double rateLevyByAge(const IberiaMarineLineslipInput& in) const;
    double rateDiscount(const IberiaMarineLineslipInput& in) const;
    double rateBrokerageForTerm(const IberiaMarineLineslipInput& in) const;
    double rateBrokerageByRoute(const IberiaMarineLineslipInput& in) const;
    double rateLoadingForPeril(const IberiaMarineLineslipInput& in) const;
    double rateLoadingByAge(const IberiaMarineLineslipInput& in) const;
    double rateReserveByRoute(const IberiaMarineLineslipInput& in) const;
    std::vector<std::string> validate(const IberiaMarineLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
