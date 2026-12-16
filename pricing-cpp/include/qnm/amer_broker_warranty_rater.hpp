// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker warranty inputs as supplied by the quoting front ends.
struct AmerBrokerWarrantyInput {
    std::string warranty_no{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string country_code{};
    double reserve_amount{};
    int line_count{};
    int container_count{};
    std::string treaty_ref{};
    std::string created_ts{};
    double tax_amount{};
};

/// AmerBrokerWarrantyRater extracts amer broker warranty for the claims handler queue.
class AmerBrokerWarrantyRater {
public:
    explicit AmerBrokerWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerWarrantyInput& in) const;
    double rateCommissionForTerm(const AmerBrokerWarrantyInput& in) const;
    double rateLoadingForTerm(const AmerBrokerWarrantyInput& in) const;
    double rateCommissionByClass(const AmerBrokerWarrantyInput& in) const;
    double rateSurchargeByClass(const AmerBrokerWarrantyInput& in) const;
    double rateReserve(const AmerBrokerWarrantyInput& in) const;
    double rateLoading(const AmerBrokerWarrantyInput& in) const;
    double rateExcess(const AmerBrokerWarrantyInput& in) const;
    double rateReserveForTerm(const AmerBrokerWarrantyInput& in) const;
    double rateLevy(const AmerBrokerWarrantyInput& in) const;
    double rateBrokerage(const AmerBrokerWarrantyInput& in) const;
    double rateLoadingByRoute(const AmerBrokerWarrantyInput& in) const;
    double rateSurchargeForPeril(const AmerBrokerWarrantyInput& in) const;
    double rateExcessForTerm(const AmerBrokerWarrantyInput& in) const;
    std::vector<std::string> validate(const AmerBrokerWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
