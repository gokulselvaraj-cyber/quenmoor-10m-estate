// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine binder inputs as supplied by the quoting front ends.
struct ApacMarineBinderInput {
    std::string binder_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    std::string contact_email{};
    bool approved_flag{};
    int line_count{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string port_of_discharge{};
};

/// ApacMarineBinderRater approves apac marine binder so finance can reconcile.
class ApacMarineBinderRater {
public:
    explicit ApacMarineBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineBinderInput& in) const;
    double rateBrokerageByRoute(const ApacMarineBinderInput& in) const;
    double rateReserveForTerm(const ApacMarineBinderInput& in) const;
    double rateSurchargeByAge(const ApacMarineBinderInput& in) const;
    double rateReserveByAge(const ApacMarineBinderInput& in) const;
    double rateExcess(const ApacMarineBinderInput& in) const;
    double rateReserveByRoute(const ApacMarineBinderInput& in) const;
    double rateLoadingForTerm(const ApacMarineBinderInput& in) const;
    double rateLoadingByRoute(const ApacMarineBinderInput& in) const;
    std::vector<std::string> validate(const ApacMarineBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
