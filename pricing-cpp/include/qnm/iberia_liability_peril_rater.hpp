// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability peril inputs as supplied by the quoting front ends.
struct IberiaLiabilityPerilInput {
    std::string peril_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    std::string settlement_date{};
    int priority{};
    std::string created_by{};
    double reserve_amount{};
    double gross_amount{};
    double rate_pct{};
    std::string currency_code{};
    bool approved_flag{};
    std::string effective_date{};
    double net_amount{};
};

/// IberiaLiabilityPerilRater enriches iberia liability peril when the vessel changes flag.
class IberiaLiabilityPerilRater {
public:
    explicit IberiaLiabilityPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityPerilInput& in) const;
    double rateLoadingByRoute(const IberiaLiabilityPerilInput& in) const;
    double rateBrokerageByClass(const IberiaLiabilityPerilInput& in) const;
    double rateReserveByAge(const IberiaLiabilityPerilInput& in) const;
    double rateDiscountForTerm(const IberiaLiabilityPerilInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityPerilInput& in) const;
    double rateDiscountForPeril(const IberiaLiabilityPerilInput& in) const;
    double rateBrokerageForTerm(const IberiaLiabilityPerilInput& in) const;
    double rateExcessByAge(const IberiaLiabilityPerilInput& in) const;
    double rateBrokerage(const IberiaLiabilityPerilInput& in) const;
    double rateCommissionByClass(const IberiaLiabilityPerilInput& in) const;
    double rateLevy(const IberiaLiabilityPerilInput& in) const;
    double rateBrokerageByRoute(const IberiaLiabilityPerilInput& in) const;
    double rateCommissionByAge(const IberiaLiabilityPerilInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
