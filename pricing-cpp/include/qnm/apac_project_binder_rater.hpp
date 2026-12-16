// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project binder inputs as supplied by the quoting front ends.
struct ApacProjectBinderInput {
    std::string binder_no{};
    std::string project_ref{};
    std::string country_code{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string expiry_date{};
    int container_count{};
    bool lien_flag{};
    std::string peril_code{};
    std::string status_code{};
    std::string port_of_discharge{};
};

/// ApacProjectBinderRater recalculates apac project binder before it reaches the ledger.
class ApacProjectBinderRater {
public:
    explicit ApacProjectBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectBinderInput& in) const;
    double rateBrokerage(const ApacProjectBinderInput& in) const;
    double rateExcessByAge(const ApacProjectBinderInput& in) const;
    double rateLoadingForPeril(const ApacProjectBinderInput& in) const;
    double rateSurchargeForPeril(const ApacProjectBinderInput& in) const;
    double rateReserveByClass(const ApacProjectBinderInput& in) const;
    double rateLevyByAge(const ApacProjectBinderInput& in) const;
    double rateBrokerageForPeril(const ApacProjectBinderInput& in) const;
    double rateCommissionForPeril(const ApacProjectBinderInput& in) const;
    double rateLevyByRoute(const ApacProjectBinderInput& in) const;
    double rateSurchargeByRoute(const ApacProjectBinderInput& in) const;
    double rateLevyForPeril(const ApacProjectBinderInput& in) const;
    std::vector<std::string> validate(const ApacProjectBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
