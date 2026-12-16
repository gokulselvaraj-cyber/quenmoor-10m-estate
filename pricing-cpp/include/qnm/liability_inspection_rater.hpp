// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability inspection inputs as supplied by the quoting front ends.
struct LiabilityInspectionInput {
    std::string inspection_no{};
    std::string liability_ref{};
    double net_amount{};
    std::string country_code{};
    std::string currency_code{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    double reserve_amount{};
};

/// LiabilityInspectionRater reports on liability inspection for sanction screening.
class LiabilityInspectionRater {
public:
    explicit LiabilityInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityInspectionInput& in) const;
    double rateLevyByRoute(const LiabilityInspectionInput& in) const;
    double rateDiscountByRoute(const LiabilityInspectionInput& in) const;
    double rateLoadingByRoute(const LiabilityInspectionInput& in) const;
    double rateExcessByAge(const LiabilityInspectionInput& in) const;
    double rateExcessByRoute(const LiabilityInspectionInput& in) const;
    double rateBrokerageByRoute(const LiabilityInspectionInput& in) const;
    double rateExcessForTerm(const LiabilityInspectionInput& in) const;
    double rateSurchargeForPeril(const LiabilityInspectionInput& in) const;
    double rateSurcharge(const LiabilityInspectionInput& in) const;
    double rateCommission(const LiabilityInspectionInput& in) const;
    std::vector<std::string> validate(const LiabilityInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
