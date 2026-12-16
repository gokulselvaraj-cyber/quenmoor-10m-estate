// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet binder inputs as supplied by the quoting front ends.
struct IberiaFleetBinderInput {
    std::string binder_no{};
    std::string fleet_ref{};
    double tax_amount{};
    double reserve_amount{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string currency_code{};
    std::string status_code{};
    bool approved_flag{};
};

/// IberiaFleetBinderRater screens iberia fleet binder for sanction screening.
class IberiaFleetBinderRater {
public:
    explicit IberiaFleetBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetBinderInput& in) const;
    double rateBrokerageForTerm(const IberiaFleetBinderInput& in) const;
    double rateLevy(const IberiaFleetBinderInput& in) const;
    double rateBrokerageByClass(const IberiaFleetBinderInput& in) const;
    double rateExcessByRoute(const IberiaFleetBinderInput& in) const;
    double rateLoadingForPeril(const IberiaFleetBinderInput& in) const;
    double rateLevyByRoute(const IberiaFleetBinderInput& in) const;
    double rateReserve(const IberiaFleetBinderInput& in) const;
    std::vector<std::string> validate(const IberiaFleetBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
