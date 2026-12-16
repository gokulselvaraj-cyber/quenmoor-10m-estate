// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo warranty inputs as supplied by the quoting front ends.
struct ApacCargoWarrantyInput {
    std::string warranty_no{};
    std::string cargo_ref{};
    std::string created_ts{};
    std::string status_code{};
    double tax_amount{};
    std::string peril_code{};
    std::string cargo_class{};
    int priority{};
    std::string remarks{};
    int line_count{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string created_by{};
};

/// ApacCargoWarrantyRater enriches apac cargo warranty for sanction screening.
class ApacCargoWarrantyRater {
public:
    explicit ApacCargoWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoWarrantyInput& in) const;
    double rateLoadingByAge(const ApacCargoWarrantyInput& in) const;
    double rateCommissionByAge(const ApacCargoWarrantyInput& in) const;
    double rateReserveByAge(const ApacCargoWarrantyInput& in) const;
    double rateCommissionByRoute(const ApacCargoWarrantyInput& in) const;
    std::vector<std::string> validate(const ApacCargoWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
