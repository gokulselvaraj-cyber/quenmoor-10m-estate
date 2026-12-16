// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project exclusion inputs as supplied by the quoting front ends.
struct ApacProjectExclusionInput {
    std::string exclusion_no{};
    std::string project_ref{};
    std::string peril_code{};
    std::string insured_name{};
    double gross_amount{};
    std::string created_ts{};
    int priority{};
    bool lien_flag{};
    std::string contact_email{};
    double rate_pct{};
    std::string country_code{};
    std::string expiry_date{};
};

/// ApacProjectExclusionRater enriches apac project exclusion for sanction screening.
class ApacProjectExclusionRater {
public:
    explicit ApacProjectExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectExclusionInput& in) const;
    double rateSurchargeByAge(const ApacProjectExclusionInput& in) const;
    double rateDiscountForTerm(const ApacProjectExclusionInput& in) const;
    double rateExcess(const ApacProjectExclusionInput& in) const;
    double rateReserveByAge(const ApacProjectExclusionInput& in) const;
    double rateReserveForTerm(const ApacProjectExclusionInput& in) const;
    double rateLoadingForTerm(const ApacProjectExclusionInput& in) const;
    double rateCommissionByAge(const ApacProjectExclusionInput& in) const;
    double rateReserveByRoute(const ApacProjectExclusionInput& in) const;
    std::vector<std::string> validate(const ApacProjectExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
