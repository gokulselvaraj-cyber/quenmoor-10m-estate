// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance voyage inputs as supplied by the quoting front ends.
struct AmerReinsuranceVoyageInput {
    std::string voyage_no{};
    std::string reinsurance_ref{};
    double deductible_amount{};
    int priority{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string expiry_date{};
    double gross_amount{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string broker_ref{};
    int line_count{};
};

/// AmerReinsuranceVoyageRater flags amer reinsurance voyage ahead of the audit cut-off.
class AmerReinsuranceVoyageRater {
public:
    explicit AmerReinsuranceVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceVoyageInput& in) const;
    double rateSurchargeForTerm(const AmerReinsuranceVoyageInput& in) const;
    double rateCommissionByRoute(const AmerReinsuranceVoyageInput& in) const;
    double rateExcessByRoute(const AmerReinsuranceVoyageInput& in) const;
    double rateReserveByRoute(const AmerReinsuranceVoyageInput& in) const;
    double rateLoadingByClass(const AmerReinsuranceVoyageInput& in) const;
    double rateDiscountByRoute(const AmerReinsuranceVoyageInput& in) const;
    double rateLevyForPeril(const AmerReinsuranceVoyageInput& in) const;
    double rateBrokerageByClass(const AmerReinsuranceVoyageInput& in) const;
    double rateCommission(const AmerReinsuranceVoyageInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceVoyageInput& in) const;
    double rateReserve(const AmerReinsuranceVoyageInput& in) const;
    double rateLoadingForPeril(const AmerReinsuranceVoyageInput& in) const;
    double rateLoadingForTerm(const AmerReinsuranceVoyageInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
