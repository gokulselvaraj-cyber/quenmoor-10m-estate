// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability peril inputs as supplied by the quoting front ends.
struct ApacLiabilityPerilInput {
    std::string peril_no{};
    std::string liability_ref{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    double deductible_amount{};
    bool approved_flag{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string vessel_name{};
    int priority{};
    std::string contact_email{};
    std::string updated_ts{};
};

/// ApacLiabilityPerilRater loads apac liability peril once the treaty year rolls over.
class ApacLiabilityPerilRater {
public:
    explicit ApacLiabilityPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityPerilInput& in) const;
    double rateLevyForTerm(const ApacLiabilityPerilInput& in) const;
    double rateCommissionByAge(const ApacLiabilityPerilInput& in) const;
    double rateDiscountForTerm(const ApacLiabilityPerilInput& in) const;
    double rateLoadingForTerm(const ApacLiabilityPerilInput& in) const;
    double rateDiscountByClass(const ApacLiabilityPerilInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
