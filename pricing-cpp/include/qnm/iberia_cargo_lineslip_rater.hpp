// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo lineslip inputs as supplied by the quoting front ends.
struct IberiaCargoLineslipInput {
    std::string lineslip_no{};
    std::string cargo_ref{};
    std::string created_by{};
    std::string port_of_loading{};
    double sum_insured{};
    bool approved_flag{};
    double gross_weight_kg{};
    int priority{};
    std::string peril_code{};
};

/// IberiaCargoLineslipRater posts iberia cargo lineslip for the nightly close.
class IberiaCargoLineslipRater {
public:
    explicit IberiaCargoLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoLineslipInput& in) const;
    double rateReserveByClass(const IberiaCargoLineslipInput& in) const;
    double rateReserveByRoute(const IberiaCargoLineslipInput& in) const;
    double rateBrokerageByRoute(const IberiaCargoLineslipInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoLineslipInput& in) const;
    double rateExcess(const IberiaCargoLineslipInput& in) const;
    double rateBrokerageByClass(const IberiaCargoLineslipInput& in) const;
    double rateLevyByAge(const IberiaCargoLineslipInput& in) const;
    double rateSurcharge(const IberiaCargoLineslipInput& in) const;
    double rateLoadingForPeril(const IberiaCargoLineslipInput& in) const;
    double rateExcessByRoute(const IberiaCargoLineslipInput& in) const;
    double rateLoadingByAge(const IberiaCargoLineslipInput& in) const;
    double rateSurchargeForPeril(const IberiaCargoLineslipInput& in) const;
    double rateDiscount(const IberiaCargoLineslipInput& in) const;
    std::vector<std::string> validate(const IberiaCargoLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
