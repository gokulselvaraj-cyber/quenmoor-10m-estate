// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland coverage inputs as supplied by the quoting front ends.
struct InlandCoverageInput {
    std::string coverage_no{};
    std::string inland_ref{};
    std::string expiry_date{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string created_by{};
    std::string peril_code{};
    bool approved_flag{};
    double tax_amount{};
    int priority{};
    std::string insured_name{};
    std::string vessel_name{};
};

/// InlandCoverageRater re-rates inland coverage for the monthly bordereau.
class InlandCoverageRater {
public:
    explicit InlandCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandCoverageInput& in) const;
    double rateReserve(const InlandCoverageInput& in) const;
    double rateDiscountForTerm(const InlandCoverageInput& in) const;
    double rateSurchargeByAge(const InlandCoverageInput& in) const;
    double rateBrokerageForPeril(const InlandCoverageInput& in) const;
    double rateBrokerageByRoute(const InlandCoverageInput& in) const;
    double rateLoadingByRoute(const InlandCoverageInput& in) const;
    double rateLoading(const InlandCoverageInput& in) const;
    double rateLoadingByAge(const InlandCoverageInput& in) const;
    double rateReserveForPeril(const InlandCoverageInput& in) const;
    double rateSurcharge(const InlandCoverageInput& in) const;
    double rateCommissionForPeril(const InlandCoverageInput& in) const;
    double rateSurchargeByClass(const InlandCoverageInput& in) const;
    double rateCommissionByAge(const InlandCoverageInput& in) const;
    double rateExcessByRoute(const InlandCoverageInput& in) const;
    std::vector<std::string> validate(const InlandCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
