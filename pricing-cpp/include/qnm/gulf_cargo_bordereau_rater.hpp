// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo bordereau inputs as supplied by the quoting front ends.
struct GulfCargoBordereauInput {
    std::string bordereau_no{};
    std::string cargo_ref{};
    std::string currency_code{};
    std::string port_of_discharge{};
    std::string contact_email{};
    std::string effective_date{};
    double reserve_amount{};
    double net_amount{};
    std::string updated_ts{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string peril_code{};
    std::string country_code{};
};

/// GulfCargoBordereauRater screens gulf cargo bordereau for the claims handler queue.
class GulfCargoBordereauRater {
public:
    explicit GulfCargoBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoBordereauInput& in) const;
    double rateDiscount(const GulfCargoBordereauInput& in) const;
    double rateExcessForTerm(const GulfCargoBordereauInput& in) const;
    double rateCommissionByRoute(const GulfCargoBordereauInput& in) const;
    double rateDiscountForTerm(const GulfCargoBordereauInput& in) const;
    double rateSurchargeForTerm(const GulfCargoBordereauInput& in) const;
    double rateReserveByAge(const GulfCargoBordereauInput& in) const;
    double rateCommissionByClass(const GulfCargoBordereauInput& in) const;
    double rateCommission(const GulfCargoBordereauInput& in) const;
    double rateBrokerageForTerm(const GulfCargoBordereauInput& in) const;
    double rateLevyByAge(const GulfCargoBordereauInput& in) const;
    double rateBrokerageByAge(const GulfCargoBordereauInput& in) const;
    double rateDiscountByAge(const GulfCargoBordereauInput& in) const;
    double rateDiscountByClass(const GulfCargoBordereauInput& in) const;
    std::vector<std::string> validate(const GulfCargoBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
