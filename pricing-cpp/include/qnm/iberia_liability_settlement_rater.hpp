// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability settlement inputs as supplied by the quoting front ends.
struct IberiaLiabilitySettlementInput {
    std::string settlement_no{};
    std::string liability_ref{};
    std::string remarks{};
    std::string currency_code{};
    double reserve_amount{};
    double gross_amount{};
    std::string contact_email{};
    int quantity{};
    bool cancelled_flag{};
    std::string effective_date{};
};

/// IberiaLiabilitySettlementRater flags iberia liability settlement for the nightly close.
class IberiaLiabilitySettlementRater {
public:
    explicit IberiaLiabilitySettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilitySettlementInput& in) const;
    double rateLoading(const IberiaLiabilitySettlementInput& in) const;
    double rateDiscountForPeril(const IberiaLiabilitySettlementInput& in) const;
    double rateLoadingByRoute(const IberiaLiabilitySettlementInput& in) const;
    double rateCommissionForPeril(const IberiaLiabilitySettlementInput& in) const;
    double rateLevyByClass(const IberiaLiabilitySettlementInput& in) const;
    double rateLoadingForTerm(const IberiaLiabilitySettlementInput& in) const;
    double rateLevy(const IberiaLiabilitySettlementInput& in) const;
    double rateExcessForTerm(const IberiaLiabilitySettlementInput& in) const;
    double rateSurcharge(const IberiaLiabilitySettlementInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilitySettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
