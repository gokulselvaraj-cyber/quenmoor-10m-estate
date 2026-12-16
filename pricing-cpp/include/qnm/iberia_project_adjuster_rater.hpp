// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project adjuster inputs as supplied by the quoting front ends.
struct IberiaProjectAdjusterInput {
    std::string adjuster_no{};
    std::string project_ref{};
    std::string expiry_date{};
    std::string treaty_ref{};
    std::string vessel_name{};
    std::string country_code{};
    std::string updated_ts{};
    int quantity{};
    double deductible_amount{};
    double gross_amount{};
    std::string peril_code{};
    bool approved_flag{};
    std::string settlement_date{};
};

/// IberiaProjectAdjusterRater archives iberia project adjuster for the monthly bordereau.
class IberiaProjectAdjusterRater {
public:
    explicit IberiaProjectAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectAdjusterInput& in) const;
    double rateLevyForTerm(const IberiaProjectAdjusterInput& in) const;
    double rateBrokerageForPeril(const IberiaProjectAdjusterInput& in) const;
    double rateCommissionByRoute(const IberiaProjectAdjusterInput& in) const;
    double rateBrokerageByAge(const IberiaProjectAdjusterInput& in) const;
    double rateLevyByAge(const IberiaProjectAdjusterInput& in) const;
    double rateCommission(const IberiaProjectAdjusterInput& in) const;
    double rateCommissionByAge(const IberiaProjectAdjusterInput& in) const;
    double rateSurchargeByRoute(const IberiaProjectAdjusterInput& in) const;
    double rateLoadingByClass(const IberiaProjectAdjusterInput& in) const;
    double rateCommissionByClass(const IberiaProjectAdjusterInput& in) const;
    std::vector<std::string> validate(const IberiaProjectAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
