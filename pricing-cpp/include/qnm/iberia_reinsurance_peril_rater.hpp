// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance peril inputs as supplied by the quoting front ends.
struct IberiaReinsurancePerilInput {
    std::string peril_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    double net_amount{};
    std::string contact_email{};
    double tax_amount{};
    std::string country_code{};
    std::string vessel_name{};
    std::string peril_code{};
    int line_count{};
    double reserve_amount{};
    std::string effective_date{};
    double deductible_amount{};
};

/// IberiaReinsurancePerilRater allocates iberia reinsurance peril so finance can reconcile.
class IberiaReinsurancePerilRater {
public:
    explicit IberiaReinsurancePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsurancePerilInput& in) const;
    double rateDiscountForPeril(const IberiaReinsurancePerilInput& in) const;
    double rateBrokerageForTerm(const IberiaReinsurancePerilInput& in) const;
    double rateReserveForPeril(const IberiaReinsurancePerilInput& in) const;
    double rateCommissionForPeril(const IberiaReinsurancePerilInput& in) const;
    double rateSurchargeByClass(const IberiaReinsurancePerilInput& in) const;
    double rateSurchargeByAge(const IberiaReinsurancePerilInput& in) const;
    double rateLevyForTerm(const IberiaReinsurancePerilInput& in) const;
    double rateExcessByRoute(const IberiaReinsurancePerilInput& in) const;
    double rateReserveByAge(const IberiaReinsurancePerilInput& in) const;
    double rateCommissionByClass(const IberiaReinsurancePerilInput& in) const;
    double rateLevy(const IberiaReinsurancePerilInput& in) const;
    double rateLevyByClass(const IberiaReinsurancePerilInput& in) const;
    std::vector<std::string> validate(const IberiaReinsurancePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
