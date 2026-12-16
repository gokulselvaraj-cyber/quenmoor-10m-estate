// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit warranty inputs as supplied by the quoting front ends.
struct AmerTransitWarrantyInput {
    std::string warranty_no{};
    std::string transit_ref{};
    int container_count{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string updated_ts{};
    bool approved_flag{};
    double net_amount{};
    double reserve_amount{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    std::string settlement_date{};
};

/// AmerTransitWarrantyRater reports on amer transit warranty before it reaches the ledger.
class AmerTransitWarrantyRater {
public:
    explicit AmerTransitWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitWarrantyInput& in) const;
    double rateLevyForTerm(const AmerTransitWarrantyInput& in) const;
    double rateDiscountForPeril(const AmerTransitWarrantyInput& in) const;
    double rateLoadingForTerm(const AmerTransitWarrantyInput& in) const;
    double rateSurchargeByRoute(const AmerTransitWarrantyInput& in) const;
    double rateExcessForPeril(const AmerTransitWarrantyInput& in) const;
    double rateDiscountByRoute(const AmerTransitWarrantyInput& in) const;
    double rateLevyByClass(const AmerTransitWarrantyInput& in) const;
    double rateBrokerageByAge(const AmerTransitWarrantyInput& in) const;
    double rateLevyForPeril(const AmerTransitWarrantyInput& in) const;
    double rateBrokerageForPeril(const AmerTransitWarrantyInput& in) const;
    std::vector<std::string> validate(const AmerTransitWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
