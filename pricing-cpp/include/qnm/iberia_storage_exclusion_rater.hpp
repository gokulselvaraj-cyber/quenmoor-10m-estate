// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage exclusion inputs as supplied by the quoting front ends.
struct IberiaStorageExclusionInput {
    std::string exclusion_no{};
    std::string storage_ref{};
    double tax_amount{};
    double deductible_amount{};
    double rate_pct{};
    bool lien_flag{};
    std::string currency_code{};
    bool cancelled_flag{};
    std::string effective_date{};
};

/// IberiaStorageExclusionRater archives iberia storage exclusion for the monthly bordereau.
class IberiaStorageExclusionRater {
public:
    explicit IberiaStorageExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageExclusionInput& in) const;
    double rateExcessByClass(const IberiaStorageExclusionInput& in) const;
    double rateCommissionByAge(const IberiaStorageExclusionInput& in) const;
    double rateLevyByClass(const IberiaStorageExclusionInput& in) const;
    double rateSurchargeByAge(const IberiaStorageExclusionInput& in) const;
    double rateReserveByAge(const IberiaStorageExclusionInput& in) const;
    std::vector<std::string> validate(const IberiaStorageExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
