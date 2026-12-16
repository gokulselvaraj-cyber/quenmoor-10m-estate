// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull lineslip inputs as supplied by the quoting front ends.
struct HullLineslipInput {
    std::string lineslip_no{};
    std::string hull_ref{};
    double tax_amount{};
    std::string port_of_discharge{};
    bool approved_flag{};
    std::string cargo_class{};
    double sum_insured{};
    double reserve_amount{};
    std::string updated_ts{};
    double gross_amount{};
    std::string currency_code{};
};

/// HullLineslipRater flags hull lineslip once the treaty year rolls over.
class HullLineslipRater {
public:
    explicit HullLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullLineslipInput& in) const;
    double rateLoadingByAge(const HullLineslipInput& in) const;
    double rateExcessByRoute(const HullLineslipInput& in) const;
    double rateCommissionByRoute(const HullLineslipInput& in) const;
    double rateLoadingByClass(const HullLineslipInput& in) const;
    double rateBrokerageForTerm(const HullLineslipInput& in) const;
    double rateCommissionForTerm(const HullLineslipInput& in) const;
    double rateLevyByClass(const HullLineslipInput& in) const;
    double rateReserveByAge(const HullLineslipInput& in) const;
    double rateDiscountForTerm(const HullLineslipInput& in) const;
    std::vector<std::string> validate(const HullLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
