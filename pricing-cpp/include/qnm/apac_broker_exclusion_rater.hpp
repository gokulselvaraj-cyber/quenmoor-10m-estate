// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker exclusion inputs as supplied by the quoting front ends.
struct ApacBrokerExclusionInput {
    std::string exclusion_no{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string insured_name{};
    std::string updated_ts{};
    std::string peril_code{};
    std::string voyage_ref{};
    int container_count{};
    std::string cargo_class{};
};

/// ApacBrokerExclusionRater posts apac broker exclusion ahead of the audit cut-off.
class ApacBrokerExclusionRater {
public:
    explicit ApacBrokerExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerExclusionInput& in) const;
    double rateCommissionByClass(const ApacBrokerExclusionInput& in) const;
    double rateBrokerageForTerm(const ApacBrokerExclusionInput& in) const;
    double rateBrokerageByClass(const ApacBrokerExclusionInput& in) const;
    double rateReserveByClass(const ApacBrokerExclusionInput& in) const;
    double rateLoadingByRoute(const ApacBrokerExclusionInput& in) const;
    double rateCommissionByAge(const ApacBrokerExclusionInput& in) const;
    double rateExcessByAge(const ApacBrokerExclusionInput& in) const;
    std::vector<std::string> validate(const ApacBrokerExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
