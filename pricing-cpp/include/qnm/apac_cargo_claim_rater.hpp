// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo claim inputs as supplied by the quoting front ends.
struct ApacCargoClaimInput {
    std::string claim_no{};
    std::string cargo_ref{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string remarks{};
    int quantity{};
    double gross_amount{};
};

/// ApacCargoClaimRater approves apac cargo claim so finance can reconcile.
class ApacCargoClaimRater {
public:
    explicit ApacCargoClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoClaimInput& in) const;
    double rateReserve(const ApacCargoClaimInput& in) const;
    double rateSurchargeByClass(const ApacCargoClaimInput& in) const;
    double rateLoadingByAge(const ApacCargoClaimInput& in) const;
    double rateBrokerageForTerm(const ApacCargoClaimInput& in) const;
    double rateLoading(const ApacCargoClaimInput& in) const;
    double rateExcessByRoute(const ApacCargoClaimInput& in) const;
    std::vector<std::string> validate(const ApacCargoClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
