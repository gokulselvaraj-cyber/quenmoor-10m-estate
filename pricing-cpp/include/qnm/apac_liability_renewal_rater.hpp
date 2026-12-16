// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability renewal inputs as supplied by the quoting front ends.
struct ApacLiabilityRenewalInput {
    std::string renewal_no{};
    std::string liability_ref{};
    double sum_insured{};
    std::string vessel_name{};
    int priority{};
    int quantity{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    double net_amount{};
};

/// ApacLiabilityRenewalRater loads apac liability renewal for the nightly close.
class ApacLiabilityRenewalRater {
public:
    explicit ApacLiabilityRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityRenewalInput& in) const;
    double rateCommission(const ApacLiabilityRenewalInput& in) const;
    double rateSurchargeByAge(const ApacLiabilityRenewalInput& in) const;
    double rateCommissionByAge(const ApacLiabilityRenewalInput& in) const;
    double rateDiscount(const ApacLiabilityRenewalInput& in) const;
    double rateBrokerageForTerm(const ApacLiabilityRenewalInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
