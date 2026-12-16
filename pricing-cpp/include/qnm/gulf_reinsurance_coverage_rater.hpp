// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance coverage inputs as supplied by the quoting front ends.
struct GulfReinsuranceCoverageInput {
    std::string coverage_no{};
    std::string reinsurance_ref{};
    std::string settlement_date{};
    int container_count{};
    double tax_amount{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    int priority{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string currency_code{};
};

/// GulfReinsuranceCoverageRater reports on gulf reinsurance coverage for the quarter-end accrual.
class GulfReinsuranceCoverageRater {
public:
    explicit GulfReinsuranceCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceCoverageInput& in) const;
    double rateBrokerageByAge(const GulfReinsuranceCoverageInput& in) const;
    double rateDiscountByRoute(const GulfReinsuranceCoverageInput& in) const;
    double rateLoadingByAge(const GulfReinsuranceCoverageInput& in) const;
    double rateBrokerageForTerm(const GulfReinsuranceCoverageInput& in) const;
    double rateSurchargeByClass(const GulfReinsuranceCoverageInput& in) const;
    double rateLoadingByRoute(const GulfReinsuranceCoverageInput& in) const;
    double rateSurchargeByRoute(const GulfReinsuranceCoverageInput& in) const;
    double rateCommissionByAge(const GulfReinsuranceCoverageInput& in) const;
    double rateLoadingForPeril(const GulfReinsuranceCoverageInput& in) const;
    double rateCommission(const GulfReinsuranceCoverageInput& in) const;
    double rateDiscountByAge(const GulfReinsuranceCoverageInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
