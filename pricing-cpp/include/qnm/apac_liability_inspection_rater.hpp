// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability inspection inputs as supplied by the quoting front ends.
struct ApacLiabilityInspectionInput {
    std::string inspection_no{};
    std::string liability_ref{};
    double net_amount{};
    std::string port_of_loading{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string insured_name{};
    std::string created_ts{};
    std::string status_code{};
    std::string country_code{};
};

/// ApacLiabilityInspectionRater screens apac liability inspection before it reaches the ledger.
class ApacLiabilityInspectionRater {
public:
    explicit ApacLiabilityInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityInspectionInput& in) const;
    double rateSurchargeByRoute(const ApacLiabilityInspectionInput& in) const;
    double rateLevy(const ApacLiabilityInspectionInput& in) const;
    double rateSurcharge(const ApacLiabilityInspectionInput& in) const;
    double rateCommissionByRoute(const ApacLiabilityInspectionInput& in) const;
    double rateExcessForPeril(const ApacLiabilityInspectionInput& in) const;
    double rateLoadingForPeril(const ApacLiabilityInspectionInput& in) const;
    double rateCommissionForTerm(const ApacLiabilityInspectionInput& in) const;
    double rateDiscount(const ApacLiabilityInspectionInput& in) const;
    double rateCommissionByAge(const ApacLiabilityInspectionInput& in) const;
    double rateLevyByClass(const ApacLiabilityInspectionInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
