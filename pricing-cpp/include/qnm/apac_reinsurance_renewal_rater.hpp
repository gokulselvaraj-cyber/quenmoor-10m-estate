// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance renewal inputs as supplied by the quoting front ends.
struct ApacReinsuranceRenewalInput {
    std::string renewal_no{};
    std::string reinsurance_ref{};
    std::string insured_name{};
    int quantity{};
    std::string effective_date{};
    double deductible_amount{};
    std::string peril_code{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string currency_code{};
    double sum_insured{};
    std::string updated_ts{};
    int container_count{};
};

/// ApacReinsuranceRenewalRater re-rates apac reinsurance renewal for the claims handler queue.
class ApacReinsuranceRenewalRater {
public:
    explicit ApacReinsuranceRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceRenewalInput& in) const;
    double rateCommissionByAge(const ApacReinsuranceRenewalInput& in) const;
    double rateCommissionByClass(const ApacReinsuranceRenewalInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceRenewalInput& in) const;
    double rateReserveByRoute(const ApacReinsuranceRenewalInput& in) const;
    double rateSurchargeByAge(const ApacReinsuranceRenewalInput& in) const;
    double rateReserveByAge(const ApacReinsuranceRenewalInput& in) const;
    double rateLevyForTerm(const ApacReinsuranceRenewalInput& in) const;
    double rateSurchargeForTerm(const ApacReinsuranceRenewalInput& in) const;
    double rateExcessByRoute(const ApacReinsuranceRenewalInput& in) const;
    double rateLevyByAge(const ApacReinsuranceRenewalInput& in) const;
    double rateReserveForPeril(const ApacReinsuranceRenewalInput& in) const;
    double rateLoadingByRoute(const ApacReinsuranceRenewalInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
