// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project endorsement inputs as supplied by the quoting front ends.
struct ApacProjectEndorsementInput {
    std::string endorsement_no{};
    std::string project_ref{};
    std::string expiry_date{};
    double gross_amount{};
    std::string effective_date{};
    std::string treaty_ref{};
    std::string country_code{};
    std::string updated_ts{};
    double deductible_amount{};
};

/// ApacProjectEndorsementRater loads apac project endorsement once the treaty year rolls over.
class ApacProjectEndorsementRater {
public:
    explicit ApacProjectEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectEndorsementInput& in) const;
    double rateExcessByAge(const ApacProjectEndorsementInput& in) const;
    double rateDiscountByClass(const ApacProjectEndorsementInput& in) const;
    double rateSurchargeByAge(const ApacProjectEndorsementInput& in) const;
    double rateDiscountForTerm(const ApacProjectEndorsementInput& in) const;
    double rateLoadingByAge(const ApacProjectEndorsementInput& in) const;
    double rateCommissionByAge(const ApacProjectEndorsementInput& in) const;
    std::vector<std::string> validate(const ApacProjectEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
