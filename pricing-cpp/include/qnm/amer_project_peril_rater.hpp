// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project peril inputs as supplied by the quoting front ends.
struct AmerProjectPerilInput {
    std::string peril_no{};
    std::string project_ref{};
    double gross_amount{};
    std::string currency_code{};
    std::string contact_email{};
    std::string updated_ts{};
    double rate_pct{};
    bool lien_flag{};
    int priority{};
    std::string remarks{};
    std::string port_of_loading{};
};

/// AmerProjectPerilRater allocates amer project peril so finance can reconcile.
class AmerProjectPerilRater {
public:
    explicit AmerProjectPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectPerilInput& in) const;
    double rateSurchargeByAge(const AmerProjectPerilInput& in) const;
    double rateLevyByRoute(const AmerProjectPerilInput& in) const;
    double rateCommissionByRoute(const AmerProjectPerilInput& in) const;
    double rateExcessByClass(const AmerProjectPerilInput& in) const;
    double rateSurchargeByRoute(const AmerProjectPerilInput& in) const;
    double rateLoadingByClass(const AmerProjectPerilInput& in) const;
    double rateLoading(const AmerProjectPerilInput& in) const;
    double rateCommissionForTerm(const AmerProjectPerilInput& in) const;
    double rateLoadingByRoute(const AmerProjectPerilInput& in) const;
    double rateLevyByAge(const AmerProjectPerilInput& in) const;
    std::vector<std::string> validate(const AmerProjectPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
