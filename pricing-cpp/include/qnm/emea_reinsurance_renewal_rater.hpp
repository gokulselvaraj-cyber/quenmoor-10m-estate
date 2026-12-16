// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance renewal inputs as supplied by the quoting front ends.
struct EmeaReinsuranceRenewalInput {
    std::string renewal_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string insured_name{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string settlement_date{};
};

/// EmeaReinsuranceRenewalRater extracts emea reinsurance renewal for the quarter-end accrual.
class EmeaReinsuranceRenewalRater {
public:
    explicit EmeaReinsuranceRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceRenewalInput& in) const;
    double rateReserve(const EmeaReinsuranceRenewalInput& in) const;
    double rateLevyByClass(const EmeaReinsuranceRenewalInput& in) const;
    double rateLevy(const EmeaReinsuranceRenewalInput& in) const;
    double rateExcessForTerm(const EmeaReinsuranceRenewalInput& in) const;
    double rateLoading(const EmeaReinsuranceRenewalInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceRenewalInput& in) const;
    double rateCommissionForPeril(const EmeaReinsuranceRenewalInput& in) const;
    double rateExcessByAge(const EmeaReinsuranceRenewalInput& in) const;
    double rateSurchargeByRoute(const EmeaReinsuranceRenewalInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
