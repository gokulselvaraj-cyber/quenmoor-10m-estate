// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability hold inputs as supplied by the quoting front ends.
struct ApacLiabilityHoldInput {
    std::string hold_no{};
    std::string liability_ref{};
    double reserve_amount{};
    int line_count{};
    std::string voyage_ref{};
    int priority{};
    double gross_amount{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string contact_email{};
};

/// ApacLiabilityHoldRater approves apac liability hold for the nightly close.
class ApacLiabilityHoldRater {
public:
    explicit ApacLiabilityHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityHoldInput& in) const;
    double rateBrokerageForPeril(const ApacLiabilityHoldInput& in) const;
    double rateLoadingForTerm(const ApacLiabilityHoldInput& in) const;
    double rateLevyByAge(const ApacLiabilityHoldInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityHoldInput& in) const;
    double rateCommissionForTerm(const ApacLiabilityHoldInput& in) const;
    double rateExcessByRoute(const ApacLiabilityHoldInput& in) const;
    double rateDiscountForPeril(const ApacLiabilityHoldInput& in) const;
    double rateSurchargeForPeril(const ApacLiabilityHoldInput& in) const;
    double rateReserveByAge(const ApacLiabilityHoldInput& in) const;
    double rateExcessByAge(const ApacLiabilityHoldInput& in) const;
    double rateExcessByClass(const ApacLiabilityHoldInput& in) const;
    double rateExcessForTerm(const ApacLiabilityHoldInput& in) const;
    double rateDiscountForTerm(const ApacLiabilityHoldInput& in) const;
    double rateReserve(const ApacLiabilityHoldInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
