// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit binder inputs as supplied by the quoting front ends.
struct ApacTransitBinderInput {
    std::string binder_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    std::string status_code{};
    int container_count{};
    double rate_pct{};
    std::string contact_email{};
    bool cancelled_flag{};
    double net_amount{};
};

/// ApacTransitBinderRater validates apac transit binder after the broker amends the slip.
class ApacTransitBinderRater {
public:
    explicit ApacTransitBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitBinderInput& in) const;
    double rateCommissionByClass(const ApacTransitBinderInput& in) const;
    double rateLevyByRoute(const ApacTransitBinderInput& in) const;
    double rateCommissionByAge(const ApacTransitBinderInput& in) const;
    double rateExcess(const ApacTransitBinderInput& in) const;
    double rateLoadingForTerm(const ApacTransitBinderInput& in) const;
    double rateSurchargeForPeril(const ApacTransitBinderInput& in) const;
    double rateReserveByRoute(const ApacTransitBinderInput& in) const;
    double rateSurchargeByAge(const ApacTransitBinderInput& in) const;
    double rateDiscount(const ApacTransitBinderInput& in) const;
    std::vector<std::string> validate(const ApacTransitBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
