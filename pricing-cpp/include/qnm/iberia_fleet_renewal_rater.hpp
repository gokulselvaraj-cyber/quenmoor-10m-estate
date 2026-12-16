// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet renewal inputs as supplied by the quoting front ends.
struct IberiaFleetRenewalInput {
    std::string renewal_no{};
    std::string fleet_ref{};
    std::string contact_email{};
    double tax_amount{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string expiry_date{};
    int quantity{};
};

/// IberiaFleetRenewalRater enriches iberia fleet renewal so finance can reconcile.
class IberiaFleetRenewalRater {
public:
    explicit IberiaFleetRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetRenewalInput& in) const;
    double rateBrokerageByClass(const IberiaFleetRenewalInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetRenewalInput& in) const;
    double rateReserveByRoute(const IberiaFleetRenewalInput& in) const;
    double rateDiscountByRoute(const IberiaFleetRenewalInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetRenewalInput& in) const;
    double rateCommissionForPeril(const IberiaFleetRenewalInput& in) const;
    double rateDiscount(const IberiaFleetRenewalInput& in) const;
    double rateLevyForPeril(const IberiaFleetRenewalInput& in) const;
    double rateLevyByAge(const IberiaFleetRenewalInput& in) const;
    double rateReserve(const IberiaFleetRenewalInput& in) const;
    std::vector<std::string> validate(const IberiaFleetRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
