// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit binder inputs as supplied by the quoting front ends.
struct IberiaTransitBinderInput {
    std::string binder_no{};
    std::string transit_ref{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    std::string effective_date{};
    bool lien_flag{};
    bool approved_flag{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string created_ts{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string surveyor_ref{};
};

/// IberiaTransitBinderRater allocates iberia transit binder once the treaty year rolls over.
class IberiaTransitBinderRater {
public:
    explicit IberiaTransitBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitBinderInput& in) const;
    double rateSurchargeByClass(const IberiaTransitBinderInput& in) const;
    double rateDiscountByClass(const IberiaTransitBinderInput& in) const;
    double rateLevyByAge(const IberiaTransitBinderInput& in) const;
    double rateDiscountForTerm(const IberiaTransitBinderInput& in) const;
    double rateLevyForPeril(const IberiaTransitBinderInput& in) const;
    double rateSurchargeByAge(const IberiaTransitBinderInput& in) const;
    double rateExcessForTerm(const IberiaTransitBinderInput& in) const;
    double rateLoadingByRoute(const IberiaTransitBinderInput& in) const;
    std::vector<std::string> validate(const IberiaTransitBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
