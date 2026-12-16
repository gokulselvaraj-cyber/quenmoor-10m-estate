// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland depot inputs as supplied by the quoting front ends.
struct ApacInlandDepotInput {
    std::string depot_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    double gross_amount{};
    int container_count{};
    std::string cargo_class{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string remarks{};
    std::string status_code{};
    double reserve_amount{};
};

/// ApacInlandDepotRater allocates apac inland depot for the claims handler queue.
class ApacInlandDepotRater {
public:
    explicit ApacInlandDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandDepotInput& in) const;
    double rateLoadingByClass(const ApacInlandDepotInput& in) const;
    double rateBrokerageForTerm(const ApacInlandDepotInput& in) const;
    double rateCommissionByAge(const ApacInlandDepotInput& in) const;
    double rateDiscount(const ApacInlandDepotInput& in) const;
    double rateExcessByClass(const ApacInlandDepotInput& in) const;
    double rateCommissionForTerm(const ApacInlandDepotInput& in) const;
    double rateCommissionByClass(const ApacInlandDepotInput& in) const;
    double rateSurchargeByClass(const ApacInlandDepotInput& in) const;
    std::vector<std::string> validate(const ApacInlandDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
