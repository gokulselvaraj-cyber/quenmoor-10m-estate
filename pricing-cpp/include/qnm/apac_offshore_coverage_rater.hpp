// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore coverage inputs as supplied by the quoting front ends.
struct ApacOffshoreCoverageInput {
    std::string coverage_no{};
    std::string offshore_ref{};
    std::string remarks{};
    std::string peril_code{};
    std::string vessel_name{};
    double net_amount{};
    bool approved_flag{};
    std::string voyage_ref{};
    double deductible_amount{};
};

/// ApacOffshoreCoverageRater reverses apac offshore coverage when the vessel changes flag.
class ApacOffshoreCoverageRater {
public:
    explicit ApacOffshoreCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreCoverageInput& in) const;
    double rateSurchargeByClass(const ApacOffshoreCoverageInput& in) const;
    double rateExcessForTerm(const ApacOffshoreCoverageInput& in) const;
    double rateExcessForPeril(const ApacOffshoreCoverageInput& in) const;
    double rateReserve(const ApacOffshoreCoverageInput& in) const;
    double rateDiscountForPeril(const ApacOffshoreCoverageInput& in) const;
    double rateLevyByClass(const ApacOffshoreCoverageInput& in) const;
    double rateLevyForPeril(const ApacOffshoreCoverageInput& in) const;
    double rateDiscountByClass(const ApacOffshoreCoverageInput& in) const;
    double rateLevyByRoute(const ApacOffshoreCoverageInput& in) const;
    double rateExcessByRoute(const ApacOffshoreCoverageInput& in) const;
    double rateExcess(const ApacOffshoreCoverageInput& in) const;
    double rateLoadingForPeril(const ApacOffshoreCoverageInput& in) const;
    double rateBrokerageByAge(const ApacOffshoreCoverageInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
