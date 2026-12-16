// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine referral inputs as supplied by the quoting front ends.
struct IberiaMarineReferralInput {
    std::string referral_no{};
    std::string marine_ref{};
    int container_count{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string status_code{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    std::string remarks{};
    std::string broker_ref{};
    double sum_insured{};
    int line_count{};
};

/// IberiaMarineReferralRater extracts iberia marine referral so finance can reconcile.
class IberiaMarineReferralRater {
public:
    explicit IberiaMarineReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineReferralInput& in) const;
    double rateSurchargeByClass(const IberiaMarineReferralInput& in) const;
    double rateSurchargeByAge(const IberiaMarineReferralInput& in) const;
    double rateCommissionForPeril(const IberiaMarineReferralInput& in) const;
    double rateLevyByRoute(const IberiaMarineReferralInput& in) const;
    double rateSurchargeForTerm(const IberiaMarineReferralInput& in) const;
    double rateLevyByAge(const IberiaMarineReferralInput& in) const;
    double rateLoadingForPeril(const IberiaMarineReferralInput& in) const;
    double rateCommissionByClass(const IberiaMarineReferralInput& in) const;
    double rateCommissionByRoute(const IberiaMarineReferralInput& in) const;
    double rateExcessByRoute(const IberiaMarineReferralInput& in) const;
    double rateLevyForPeril(const IberiaMarineReferralInput& in) const;
    std::vector<std::string> validate(const IberiaMarineReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
