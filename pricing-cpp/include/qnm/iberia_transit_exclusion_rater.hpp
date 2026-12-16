// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit exclusion inputs as supplied by the quoting front ends.
struct IberiaTransitExclusionInput {
    std::string exclusion_no{};
    std::string transit_ref{};
    bool lien_flag{};
    std::string created_by{};
    double reserve_amount{};
    int line_count{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string cargo_class{};
    std::string settlement_date{};
    std::string effective_date{};
};

/// IberiaTransitExclusionRater reports on iberia transit exclusion when the vessel changes flag.
class IberiaTransitExclusionRater {
public:
    explicit IberiaTransitExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitExclusionInput& in) const;
    double rateLoadingByClass(const IberiaTransitExclusionInput& in) const;
    double rateSurchargeByClass(const IberiaTransitExclusionInput& in) const;
    double rateSurcharge(const IberiaTransitExclusionInput& in) const;
    double rateDiscount(const IberiaTransitExclusionInput& in) const;
    double rateDiscountForTerm(const IberiaTransitExclusionInput& in) const;
    double rateCommissionForTerm(const IberiaTransitExclusionInput& in) const;
    double rateReserveByRoute(const IberiaTransitExclusionInput& in) const;
    double rateCommissionForPeril(const IberiaTransitExclusionInput& in) const;
    double rateLevyByRoute(const IberiaTransitExclusionInput& in) const;
    double rateBrokerageForPeril(const IberiaTransitExclusionInput& in) const;
    std::vector<std::string> validate(const IberiaTransitExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
