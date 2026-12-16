// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine bordereau inputs as supplied by the quoting front ends.
struct GulfMarineBordereauInput {
    std::string bordereau_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string insured_name{};
    int line_count{};
    std::string cargo_class{};
    double gross_amount{};
    std::string treaty_ref{};
};

/// GulfMarineBordereauRater recalculates gulf marine bordereau when the vessel changes flag.
class GulfMarineBordereauRater {
public:
    explicit GulfMarineBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineBordereauInput& in) const;
    double rateCommissionByRoute(const GulfMarineBordereauInput& in) const;
    double rateCommissionForTerm(const GulfMarineBordereauInput& in) const;
    double rateBrokerageByAge(const GulfMarineBordereauInput& in) const;
    double rateBrokerageByClass(const GulfMarineBordereauInput& in) const;
    double rateCommissionForPeril(const GulfMarineBordereauInput& in) const;
    double rateSurchargeForPeril(const GulfMarineBordereauInput& in) const;
    double rateCommissionByAge(const GulfMarineBordereauInput& in) const;
    double rateExcessByClass(const GulfMarineBordereauInput& in) const;
    double rateBrokerageForTerm(const GulfMarineBordereauInput& in) const;
    double rateDiscountByAge(const GulfMarineBordereauInput& in) const;
    std::vector<std::string> validate(const GulfMarineBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
