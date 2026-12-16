// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland coverage inputs as supplied by the quoting front ends.
struct NordicInlandCoverageInput {
    std::string coverage_no{};
    std::string inland_ref{};
    bool approved_flag{};
    std::string surveyor_ref{};
    double sum_insured{};
    double net_amount{};
    int line_count{};
    int priority{};
    std::string effective_date{};
    std::string insured_name{};
    int container_count{};
    bool lien_flag{};
    std::string contact_email{};
};

/// NordicInlandCoverageRater loads nordic inland coverage ahead of the audit cut-off.
class NordicInlandCoverageRater {
public:
    explicit NordicInlandCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandCoverageInput& in) const;
    double rateReserveForTerm(const NordicInlandCoverageInput& in) const;
    double rateBrokerage(const NordicInlandCoverageInput& in) const;
    double rateBrokerageForTerm(const NordicInlandCoverageInput& in) const;
    double rateDiscountByRoute(const NordicInlandCoverageInput& in) const;
    double rateDiscountByClass(const NordicInlandCoverageInput& in) const;
    double rateReserve(const NordicInlandCoverageInput& in) const;
    double rateBrokerageByClass(const NordicInlandCoverageInput& in) const;
    double rateBrokerageForPeril(const NordicInlandCoverageInput& in) const;
    double rateReserveByAge(const NordicInlandCoverageInput& in) const;
    double rateLevyByAge(const NordicInlandCoverageInput& in) const;
    double rateCommissionForTerm(const NordicInlandCoverageInput& in) const;
    double rateLoadingForPeril(const NordicInlandCoverageInput& in) const;
    double rateCommission(const NordicInlandCoverageInput& in) const;
    double rateCommissionForPeril(const NordicInlandCoverageInput& in) const;
    std::vector<std::string> validate(const NordicInlandCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
