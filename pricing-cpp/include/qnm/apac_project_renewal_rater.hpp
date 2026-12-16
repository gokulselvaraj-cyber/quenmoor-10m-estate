// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project renewal inputs as supplied by the quoting front ends.
struct ApacProjectRenewalInput {
    std::string renewal_no{};
    std::string project_ref{};
    std::string effective_date{};
    int container_count{};
    int priority{};
    bool lien_flag{};
    std::string country_code{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string created_by{};
    std::string voyage_ref{};
    double reserve_amount{};
};

/// ApacProjectRenewalRater posts apac project renewal for the nightly close.
class ApacProjectRenewalRater {
public:
    explicit ApacProjectRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectRenewalInput& in) const;
    double rateReserveForTerm(const ApacProjectRenewalInput& in) const;
    double rateSurchargeByRoute(const ApacProjectRenewalInput& in) const;
    double rateDiscountByClass(const ApacProjectRenewalInput& in) const;
    double rateBrokerageByClass(const ApacProjectRenewalInput& in) const;
    double rateDiscountByAge(const ApacProjectRenewalInput& in) const;
    double rateReserveByClass(const ApacProjectRenewalInput& in) const;
    double rateLoading(const ApacProjectRenewalInput& in) const;
    std::vector<std::string> validate(const ApacProjectRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
