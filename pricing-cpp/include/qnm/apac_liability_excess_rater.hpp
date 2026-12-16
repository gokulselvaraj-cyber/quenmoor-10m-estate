// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability excess inputs as supplied by the quoting front ends.
struct ApacLiabilityExcessInput {
    std::string excess_no{};
    std::string liability_ref{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string status_code{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string treaty_ref{};
    std::string contact_email{};
};

/// ApacLiabilityExcessRater reports on apac liability excess for the claims handler queue.
class ApacLiabilityExcessRater {
public:
    explicit ApacLiabilityExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityExcessInput& in) const;
    double rateExcessByAge(const ApacLiabilityExcessInput& in) const;
    double rateReserveByRoute(const ApacLiabilityExcessInput& in) const;
    double rateLevyForTerm(const ApacLiabilityExcessInput& in) const;
    double rateDiscountByAge(const ApacLiabilityExcessInput& in) const;
    double rateLevyByRoute(const ApacLiabilityExcessInput& in) const;
    double rateExcessForTerm(const ApacLiabilityExcessInput& in) const;
    double rateLoadingByAge(const ApacLiabilityExcessInput& in) const;
    double rateBrokerageByClass(const ApacLiabilityExcessInput& in) const;
    double rateDiscountForTerm(const ApacLiabilityExcessInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
