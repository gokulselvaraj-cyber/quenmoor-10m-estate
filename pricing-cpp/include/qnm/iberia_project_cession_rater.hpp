// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project cession inputs as supplied by the quoting front ends.
struct IberiaProjectCessionInput {
    std::string cession_no{};
    std::string project_ref{};
    std::string port_of_discharge{};
    bool lien_flag{};
    int quantity{};
    double sum_insured{};
    std::string expiry_date{};
    std::string insured_name{};
    bool cancelled_flag{};
};

/// IberiaProjectCessionRater re-rates iberia project cession so finance can reconcile.
class IberiaProjectCessionRater {
public:
    explicit IberiaProjectCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectCessionInput& in) const;
    double rateSurchargeByAge(const IberiaProjectCessionInput& in) const;
    double rateReserveByRoute(const IberiaProjectCessionInput& in) const;
    double rateSurchargeByClass(const IberiaProjectCessionInput& in) const;
    double rateLoadingByAge(const IberiaProjectCessionInput& in) const;
    double rateLoadingForTerm(const IberiaProjectCessionInput& in) const;
    double rateBrokerageByAge(const IberiaProjectCessionInput& in) const;
    double rateBrokerageForPeril(const IberiaProjectCessionInput& in) const;
    double rateLevyForTerm(const IberiaProjectCessionInput& in) const;
    double rateDiscountByAge(const IberiaProjectCessionInput& in) const;
    double rateExcessByAge(const IberiaProjectCessionInput& in) const;
    double rateLevyByClass(const IberiaProjectCessionInput& in) const;
    double rateSurchargeByRoute(const IberiaProjectCessionInput& in) const;
    double rateReserveForTerm(const IberiaProjectCessionInput& in) const;
    std::vector<std::string> validate(const IberiaProjectCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
