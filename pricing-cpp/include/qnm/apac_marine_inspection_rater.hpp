// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine inspection inputs as supplied by the quoting front ends.
struct ApacMarineInspectionInput {
    std::string inspection_no{};
    std::string marine_ref{};
    double sum_insured{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string country_code{};
    std::string created_ts{};
    bool lien_flag{};
    int quantity{};
    std::string treaty_ref{};
};

/// ApacMarineInspectionRater screens apac marine inspection when the vessel changes flag.
class ApacMarineInspectionRater {
public:
    explicit ApacMarineInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineInspectionInput& in) const;
    double rateDiscountForPeril(const ApacMarineInspectionInput& in) const;
    double rateLevy(const ApacMarineInspectionInput& in) const;
    double rateCommissionByAge(const ApacMarineInspectionInput& in) const;
    double rateBrokerageByAge(const ApacMarineInspectionInput& in) const;
    double rateCommissionByClass(const ApacMarineInspectionInput& in) const;
    double rateExcessForTerm(const ApacMarineInspectionInput& in) const;
    double rateDiscount(const ApacMarineInspectionInput& in) const;
    double rateExcessForPeril(const ApacMarineInspectionInput& in) const;
    double rateLoading(const ApacMarineInspectionInput& in) const;
    double rateSurchargeByClass(const ApacMarineInspectionInput& in) const;
    double rateSurchargeByAge(const ApacMarineInspectionInput& in) const;
    double rateLoadingByRoute(const ApacMarineInspectionInput& in) const;
    std::vector<std::string> validate(const ApacMarineInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
