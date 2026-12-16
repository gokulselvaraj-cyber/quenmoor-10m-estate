// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance adjuster inputs as supplied by the quoting front ends.
struct IberiaReinsuranceAdjusterInput {
    std::string adjuster_no{};
    std::string reinsurance_ref{};
    std::string effective_date{};
    double gross_amount{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string settlement_date{};
    int line_count{};
    std::string contact_email{};
    double rate_pct{};
    int priority{};
};

/// IberiaReinsuranceAdjusterRater enriches iberia reinsurance adjuster when the surveyor report arrives.
class IberiaReinsuranceAdjusterRater {
public:
    explicit IberiaReinsuranceAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceAdjusterInput& in) const;
    double rateSurchargeByRoute(const IberiaReinsuranceAdjusterInput& in) const;
    double rateSurchargeForTerm(const IberiaReinsuranceAdjusterInput& in) const;
    double rateDiscountForPeril(const IberiaReinsuranceAdjusterInput& in) const;
    double rateDiscount(const IberiaReinsuranceAdjusterInput& in) const;
    double rateLoadingForTerm(const IberiaReinsuranceAdjusterInput& in) const;
    double rateReserveByRoute(const IberiaReinsuranceAdjusterInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceAdjusterInput& in) const;
    double rateCommission(const IberiaReinsuranceAdjusterInput& in) const;
    double rateLevy(const IberiaReinsuranceAdjusterInput& in) const;
    double rateLoading(const IberiaReinsuranceAdjusterInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
