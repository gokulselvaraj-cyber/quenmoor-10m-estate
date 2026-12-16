// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability recovery inputs as supplied by the quoting front ends.
struct ApacLiabilityRecoveryInput {
    std::string recovery_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string created_ts{};
    std::string contact_email{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string remarks{};
    std::string treaty_ref{};
};

/// ApacLiabilityRecoveryRater posts apac liability recovery for the nightly close.
class ApacLiabilityRecoveryRater {
public:
    explicit ApacLiabilityRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityRecoveryInput& in) const;
    double rateLevyByRoute(const ApacLiabilityRecoveryInput& in) const;
    double rateReserveByRoute(const ApacLiabilityRecoveryInput& in) const;
    double rateCommissionForPeril(const ApacLiabilityRecoveryInput& in) const;
    double rateSurcharge(const ApacLiabilityRecoveryInput& in) const;
    double rateBrokerageByRoute(const ApacLiabilityRecoveryInput& in) const;
    double rateBrokerageForPeril(const ApacLiabilityRecoveryInput& in) const;
    double rateReserveForTerm(const ApacLiabilityRecoveryInput& in) const;
    double rateBrokerage(const ApacLiabilityRecoveryInput& in) const;
    double rateLevyByClass(const ApacLiabilityRecoveryInput& in) const;
    double rateDiscountForTerm(const ApacLiabilityRecoveryInput& in) const;
    double rateLoadingForTerm(const ApacLiabilityRecoveryInput& in) const;
    double rateCommissionByClass(const ApacLiabilityRecoveryInput& in) const;
    double rateLoadingByClass(const ApacLiabilityRecoveryInput& in) const;
    double rateExcessForTerm(const ApacLiabilityRecoveryInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
