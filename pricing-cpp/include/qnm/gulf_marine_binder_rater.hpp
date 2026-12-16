// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine binder inputs as supplied by the quoting front ends.
struct GulfMarineBinderInput {
    std::string binder_no{};
    std::string marine_ref{};
    double net_amount{};
    bool lien_flag{};
    std::string peril_code{};
    std::string settlement_date{};
    std::string expiry_date{};
    bool cancelled_flag{};
    std::string created_by{};
};

/// GulfMarineBinderRater reverses gulf marine binder for the nightly close.
class GulfMarineBinderRater {
public:
    explicit GulfMarineBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineBinderInput& in) const;
    double rateSurchargeByRoute(const GulfMarineBinderInput& in) const;
    double rateLevy(const GulfMarineBinderInput& in) const;
    double rateLevyByRoute(const GulfMarineBinderInput& in) const;
    double rateSurchargeByAge(const GulfMarineBinderInput& in) const;
    double rateLoadingByClass(const GulfMarineBinderInput& in) const;
    double rateCommissionByRoute(const GulfMarineBinderInput& in) const;
    double rateBrokerage(const GulfMarineBinderInput& in) const;
    double rateLoading(const GulfMarineBinderInput& in) const;
    std::vector<std::string> validate(const GulfMarineBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
