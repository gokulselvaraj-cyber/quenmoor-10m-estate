// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability endorsement inputs as supplied by the quoting front ends.
struct ApacLiabilityEndorsementInput {
    std::string endorsement_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    int container_count{};
    std::string expiry_date{};
    std::string status_code{};
    double net_amount{};
    std::string port_of_loading{};
    std::string currency_code{};
    std::string created_ts{};
};

/// ApacLiabilityEndorsementRater allocates apac liability endorsement so finance can reconcile.
class ApacLiabilityEndorsementRater {
public:
    explicit ApacLiabilityEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityEndorsementInput& in) const;
    double rateCommissionForTerm(const ApacLiabilityEndorsementInput& in) const;
    double rateSurcharge(const ApacLiabilityEndorsementInput& in) const;
    double rateLevyByClass(const ApacLiabilityEndorsementInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityEndorsementInput& in) const;
    double rateReserveByRoute(const ApacLiabilityEndorsementInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
