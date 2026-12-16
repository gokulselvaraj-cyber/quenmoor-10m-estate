// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability excess inputs as supplied by the quoting front ends.
struct AmerLiabilityExcessInput {
    std::string excess_no{};
    std::string liability_ref{};
    double deductible_amount{};
    int container_count{};
    int line_count{};
    std::string effective_date{};
    double net_amount{};
    std::string status_code{};
    std::string remarks{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string voyage_ref{};
};

/// AmerLiabilityExcessRater extracts amer liability excess for the quarter-end accrual.
class AmerLiabilityExcessRater {
public:
    explicit AmerLiabilityExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityExcessInput& in) const;
    double rateDiscount(const AmerLiabilityExcessInput& in) const;
    double rateReserveForTerm(const AmerLiabilityExcessInput& in) const;
    double rateBrokerageForPeril(const AmerLiabilityExcessInput& in) const;
    double rateDiscountForTerm(const AmerLiabilityExcessInput& in) const;
    double rateSurchargeForPeril(const AmerLiabilityExcessInput& in) const;
    double rateLoadingByClass(const AmerLiabilityExcessInput& in) const;
    double rateCommission(const AmerLiabilityExcessInput& in) const;
    double rateReserveForPeril(const AmerLiabilityExcessInput& in) const;
    double rateLoadingForTerm(const AmerLiabilityExcessInput& in) const;
    double rateBrokerageByRoute(const AmerLiabilityExcessInput& in) const;
    double rateBrokerageForTerm(const AmerLiabilityExcessInput& in) const;
    double rateBrokerageByAge(const AmerLiabilityExcessInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
