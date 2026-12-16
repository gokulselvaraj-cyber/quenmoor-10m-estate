// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage limit inputs as supplied by the quoting front ends.
struct ApacStorageLimitInput {
    std::string limit_no{};
    std::string storage_ref{};
    double tax_amount{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string effective_date{};
    std::string port_of_discharge{};
    bool lien_flag{};
    int priority{};
    std::string remarks{};
};

/// ApacStorageLimitRater reports on apac storage limit so finance can reconcile.
class ApacStorageLimitRater {
public:
    explicit ApacStorageLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageLimitInput& in) const;
    double rateReserveByAge(const ApacStorageLimitInput& in) const;
    double rateSurcharge(const ApacStorageLimitInput& in) const;
    double rateSurchargeByRoute(const ApacStorageLimitInput& in) const;
    double rateCommissionByAge(const ApacStorageLimitInput& in) const;
    double rateLevyByRoute(const ApacStorageLimitInput& in) const;
    double rateExcessByAge(const ApacStorageLimitInput& in) const;
    double rateSurchargeByAge(const ApacStorageLimitInput& in) const;
    double rateLevyByAge(const ApacStorageLimitInput& in) const;
    double rateLoading(const ApacStorageLimitInput& in) const;
    std::vector<std::string> validate(const ApacStorageLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
