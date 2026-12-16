// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker endorsement inputs as supplied by the quoting front ends.
struct ApacBrokerEndorsementInput {
    std::string endorsement_no{};
    std::string broker_ref{};
    double rate_pct{};
    std::string cargo_class{};
    std::string remarks{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string country_code{};
    std::string peril_code{};
    double deductible_amount{};
};

/// ApacBrokerEndorsementRater approves apac broker endorsement for the claims handler queue.
class ApacBrokerEndorsementRater {
public:
    explicit ApacBrokerEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerEndorsementInput& in) const;
    double rateReserveByAge(const ApacBrokerEndorsementInput& in) const;
    double rateLoadingByRoute(const ApacBrokerEndorsementInput& in) const;
    double rateDiscountForTerm(const ApacBrokerEndorsementInput& in) const;
    double rateExcessByRoute(const ApacBrokerEndorsementInput& in) const;
    double rateLoadingByClass(const ApacBrokerEndorsementInput& in) const;
    double rateLoadingForPeril(const ApacBrokerEndorsementInput& in) const;
    double rateSurchargeByAge(const ApacBrokerEndorsementInput& in) const;
    std::vector<std::string> validate(const ApacBrokerEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
