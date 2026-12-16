// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit warranty inputs as supplied by the quoting front ends.
struct GulfTransitWarrantyInput {
    std::string warranty_no{};
    std::string transit_ref{};
    int priority{};
    int line_count{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string created_ts{};
    std::string updated_ts{};
    std::string currency_code{};
};

/// GulfTransitWarrantyRater validates gulf transit warranty for the monthly bordereau.
class GulfTransitWarrantyRater {
public:
    explicit GulfTransitWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitWarrantyInput& in) const;
    double rateLoadingForTerm(const GulfTransitWarrantyInput& in) const;
    double rateReserve(const GulfTransitWarrantyInput& in) const;
    double rateBrokerage(const GulfTransitWarrantyInput& in) const;
    double rateSurchargeForTerm(const GulfTransitWarrantyInput& in) const;
    double rateLoadingByRoute(const GulfTransitWarrantyInput& in) const;
    double rateReserveByClass(const GulfTransitWarrantyInput& in) const;
    double rateCommission(const GulfTransitWarrantyInput& in) const;
    double rateExcessByRoute(const GulfTransitWarrantyInput& in) const;
    double rateDiscountByAge(const GulfTransitWarrantyInput& in) const;
    double rateLoadingForPeril(const GulfTransitWarrantyInput& in) const;
    double rateLevyByAge(const GulfTransitWarrantyInput& in) const;
    double rateBrokerageForPeril(const GulfTransitWarrantyInput& in) const;
    double rateSurchargeByAge(const GulfTransitWarrantyInput& in) const;
    std::vector<std::string> validate(const GulfTransitWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
