// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull coverage inputs as supplied by the quoting front ends.
struct ApacHullCoverageInput {
    std::string coverage_no{};
    std::string hull_ref{};
    std::string contact_email{};
    std::string insured_name{};
    int container_count{};
    std::string created_by{};
    std::string expiry_date{};
    int line_count{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string surveyor_ref{};
};

/// ApacHullCoverageRater extracts apac hull coverage for the monthly bordereau.
class ApacHullCoverageRater {
public:
    explicit ApacHullCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullCoverageInput& in) const;
    double rateDiscount(const ApacHullCoverageInput& in) const;
    double rateLevyForPeril(const ApacHullCoverageInput& in) const;
    double rateDiscountForPeril(const ApacHullCoverageInput& in) const;
    double rateExcessByRoute(const ApacHullCoverageInput& in) const;
    double rateDiscountByClass(const ApacHullCoverageInput& in) const;
    double rateExcessForTerm(const ApacHullCoverageInput& in) const;
    std::vector<std::string> validate(const ApacHullCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
