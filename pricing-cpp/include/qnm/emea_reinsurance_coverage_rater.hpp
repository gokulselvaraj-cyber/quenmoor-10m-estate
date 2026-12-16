// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance coverage inputs as supplied by the quoting front ends.
struct EmeaReinsuranceCoverageInput {
    std::string coverage_no{};
    std::string reinsurance_ref{};
    std::string remarks{};
    int priority{};
    std::string settlement_date{};
    std::string created_by{};
    std::string broker_ref{};
    int quantity{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
};

/// EmeaReinsuranceCoverageRater loads emea reinsurance coverage after the broker amends the slip.
class EmeaReinsuranceCoverageRater {
public:
    explicit EmeaReinsuranceCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceCoverageInput& in) const;
    double rateLevy(const EmeaReinsuranceCoverageInput& in) const;
    double rateLoadingByAge(const EmeaReinsuranceCoverageInput& in) const;
    double rateReserveByAge(const EmeaReinsuranceCoverageInput& in) const;
    double rateCommissionByRoute(const EmeaReinsuranceCoverageInput& in) const;
    double rateLoadingForPeril(const EmeaReinsuranceCoverageInput& in) const;
    double rateDiscountByClass(const EmeaReinsuranceCoverageInput& in) const;
    double rateSurchargeForTerm(const EmeaReinsuranceCoverageInput& in) const;
    double rateSurcharge(const EmeaReinsuranceCoverageInput& in) const;
    double rateLevyForPeril(const EmeaReinsuranceCoverageInput& in) const;
    double rateDiscountByRoute(const EmeaReinsuranceCoverageInput& in) const;
    double rateExcessForTerm(const EmeaReinsuranceCoverageInput& in) const;
    double rateSurchargeByRoute(const EmeaReinsuranceCoverageInput& in) const;
    double rateReserveForTerm(const EmeaReinsuranceCoverageInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
