// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project depot inputs as supplied by the quoting front ends.
struct IberiaProjectDepotInput {
    std::string depot_no{};
    std::string project_ref{};
    std::string country_code{};
    std::string contact_email{};
    std::string remarks{};
    double sum_insured{};
    std::string surveyor_ref{};
    int line_count{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string effective_date{};
};

/// IberiaProjectDepotRater reverses iberia project depot when the vessel changes flag.
class IberiaProjectDepotRater {
public:
    explicit IberiaProjectDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectDepotInput& in) const;
    double rateDiscount(const IberiaProjectDepotInput& in) const;
    double rateReserveForTerm(const IberiaProjectDepotInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectDepotInput& in) const;
    double rateDiscountByAge(const IberiaProjectDepotInput& in) const;
    double rateDiscountForPeril(const IberiaProjectDepotInput& in) const;
    std::vector<std::string> validate(const IberiaProjectDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
