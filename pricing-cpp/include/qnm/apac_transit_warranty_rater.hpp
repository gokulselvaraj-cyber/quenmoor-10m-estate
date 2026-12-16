// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit warranty inputs as supplied by the quoting front ends.
struct ApacTransitWarrantyInput {
    std::string warranty_no{};
    std::string transit_ref{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    int priority{};
    double reserve_amount{};
    std::string created_by{};
    std::string remarks{};
    std::string effective_date{};
    std::string created_ts{};
    std::string updated_ts{};
};

/// ApacTransitWarrantyRater reverses apac transit warranty once the treaty year rolls over.
class ApacTransitWarrantyRater {
public:
    explicit ApacTransitWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitWarrantyInput& in) const;
    double rateCommissionByRoute(const ApacTransitWarrantyInput& in) const;
    double rateLevyByClass(const ApacTransitWarrantyInput& in) const;
    double rateLoading(const ApacTransitWarrantyInput& in) const;
    double rateCommissionForTerm(const ApacTransitWarrantyInput& in) const;
    double rateLevyByRoute(const ApacTransitWarrantyInput& in) const;
    double rateDiscountByRoute(const ApacTransitWarrantyInput& in) const;
    double rateLoadingForTerm(const ApacTransitWarrantyInput& in) const;
    double rateBrokerageByAge(const ApacTransitWarrantyInput& in) const;
    double rateSurchargeByRoute(const ApacTransitWarrantyInput& in) const;
    double rateReserveForPeril(const ApacTransitWarrantyInput& in) const;
    std::vector<std::string> validate(const ApacTransitWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
