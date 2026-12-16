// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland accumulation inputs as supplied by the quoting front ends.
struct ApacInlandAccumulationInput {
    std::string accumulation_no{};
    std::string inland_ref{};
    double net_amount{};
    double deductible_amount{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string cargo_class{};
    int container_count{};
    std::string treaty_ref{};
    bool lien_flag{};
};

/// ApacInlandAccumulationRater validates apac inland accumulation when the vessel changes flag.
class ApacInlandAccumulationRater {
public:
    explicit ApacInlandAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandAccumulationInput& in) const;
    double rateSurchargeForTerm(const ApacInlandAccumulationInput& in) const;
    double rateExcessForPeril(const ApacInlandAccumulationInput& in) const;
    double rateCommissionForPeril(const ApacInlandAccumulationInput& in) const;
    double rateExcessByClass(const ApacInlandAccumulationInput& in) const;
    double rateLevyForTerm(const ApacInlandAccumulationInput& in) const;
    double rateSurchargeByAge(const ApacInlandAccumulationInput& in) const;
    double rateDiscountByRoute(const ApacInlandAccumulationInput& in) const;
    double rateReserve(const ApacInlandAccumulationInput& in) const;
    std::vector<std::string> validate(const ApacInlandAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
