// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project container inputs as supplied by the quoting front ends.
struct ApacProjectContainerInput {
    std::string container_no{};
    std::string project_ref{};
    int line_count{};
    bool cancelled_flag{};
    double reserve_amount{};
    double sum_insured{};
    std::string vessel_name{};
    std::string effective_date{};
    double tax_amount{};
    std::string created_by{};
    double gross_weight_kg{};
    double net_amount{};
};

/// ApacProjectContainerRater archives apac project container for the claims handler queue.
class ApacProjectContainerRater {
public:
    explicit ApacProjectContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectContainerInput& in) const;
    double rateReserve(const ApacProjectContainerInput& in) const;
    double rateLoadingByAge(const ApacProjectContainerInput& in) const;
    double rateReserveByAge(const ApacProjectContainerInput& in) const;
    double rateExcess(const ApacProjectContainerInput& in) const;
    double rateReserveByClass(const ApacProjectContainerInput& in) const;
    double rateCommissionForTerm(const ApacProjectContainerInput& in) const;
    double rateLoadingByRoute(const ApacProjectContainerInput& in) const;
    double rateDiscountByRoute(const ApacProjectContainerInput& in) const;
    double rateSurchargeByRoute(const ApacProjectContainerInput& in) const;
    double rateDiscountByClass(const ApacProjectContainerInput& in) const;
    double rateLevy(const ApacProjectContainerInput& in) const;
    std::vector<std::string> validate(const ApacProjectContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
