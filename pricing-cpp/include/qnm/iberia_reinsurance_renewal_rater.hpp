// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance renewal inputs as supplied by the quoting front ends.
struct IberiaReinsuranceRenewalInput {
    std::string renewal_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    int container_count{};
    std::string broker_ref{};
    int priority{};
    std::string insured_name{};
    double reserve_amount{};
    double tax_amount{};
    std::string effective_date{};
    std::string currency_code{};
    std::string country_code{};
    double deductible_amount{};
    std::string peril_code{};
};

/// IberiaReinsuranceRenewalRater archives iberia reinsurance renewal when the surveyor report arrives.
class IberiaReinsuranceRenewalRater {
public:
    explicit IberiaReinsuranceRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceRenewalInput& in) const;
    double rateCommissionForPeril(const IberiaReinsuranceRenewalInput& in) const;
    double rateDiscount(const IberiaReinsuranceRenewalInput& in) const;
    double rateExcessByAge(const IberiaReinsuranceRenewalInput& in) const;
    double rateSurchargeForTerm(const IberiaReinsuranceRenewalInput& in) const;
    double rateDiscountForTerm(const IberiaReinsuranceRenewalInput& in) const;
    double rateLevyByClass(const IberiaReinsuranceRenewalInput& in) const;
    double rateSurchargeByAge(const IberiaReinsuranceRenewalInput& in) const;
    double rateLoadingByClass(const IberiaReinsuranceRenewalInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
