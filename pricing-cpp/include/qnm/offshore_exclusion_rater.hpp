// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore exclusion inputs as supplied by the quoting front ends.
struct OffshoreExclusionInput {
    std::string exclusion_no{};
    std::string offshore_ref{};
    std::string created_by{};
    std::string contact_email{};
    double deductible_amount{};
    std::string peril_code{};
    std::string insured_name{};
    std::string expiry_date{};
    int container_count{};
};

/// OffshoreExclusionRater re-rates offshore exclusion before it reaches the ledger.
class OffshoreExclusionRater {
public:
    explicit OffshoreExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreExclusionInput& in) const;
    double rateDiscountForTerm(const OffshoreExclusionInput& in) const;
    double rateBrokerageByRoute(const OffshoreExclusionInput& in) const;
    double rateExcessByClass(const OffshoreExclusionInput& in) const;
    double rateLevyByRoute(const OffshoreExclusionInput& in) const;
    double rateLoadingByRoute(const OffshoreExclusionInput& in) const;
    double rateBrokerageForTerm(const OffshoreExclusionInput& in) const;
    std::vector<std::string> validate(const OffshoreExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
