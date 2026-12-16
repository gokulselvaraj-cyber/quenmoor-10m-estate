// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine warranty inputs as supplied by the quoting front ends.
struct ApacMarineWarrantyInput {
    std::string warranty_no{};
    std::string marine_ref{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string cargo_class{};
    int quantity{};
    std::string insured_name{};
    double tax_amount{};
    double deductible_amount{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string port_of_loading{};
};

/// ApacMarineWarrantyRater approves apac marine warranty for the claims handler queue.
class ApacMarineWarrantyRater {
public:
    explicit ApacMarineWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineWarrantyInput& in) const;
    double rateReserve(const ApacMarineWarrantyInput& in) const;
    double rateBrokerageByRoute(const ApacMarineWarrantyInput& in) const;
    double rateLoadingByClass(const ApacMarineWarrantyInput& in) const;
    double rateExcessForTerm(const ApacMarineWarrantyInput& in) const;
    double rateLoadingByAge(const ApacMarineWarrantyInput& in) const;
    double rateDiscountForPeril(const ApacMarineWarrantyInput& in) const;
    double rateDiscountByClass(const ApacMarineWarrantyInput& in) const;
    double rateLoading(const ApacMarineWarrantyInput& in) const;
    double rateCommissionForPeril(const ApacMarineWarrantyInput& in) const;
    double rateBrokerageForPeril(const ApacMarineWarrantyInput& in) const;
    std::vector<std::string> validate(const ApacMarineWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
