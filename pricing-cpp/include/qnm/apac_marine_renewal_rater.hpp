// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine renewal inputs as supplied by the quoting front ends.
struct ApacMarineRenewalInput {
    std::string renewal_no{};
    std::string marine_ref{};
    std::string cargo_class{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string expiry_date{};
    bool approved_flag{};
    double sum_insured{};
    std::string voyage_ref{};
    int line_count{};
};

/// ApacMarineRenewalRater reconciles apac marine renewal for the nightly close.
class ApacMarineRenewalRater {
public:
    explicit ApacMarineRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineRenewalInput& in) const;
    double rateExcessForTerm(const ApacMarineRenewalInput& in) const;
    double rateReserve(const ApacMarineRenewalInput& in) const;
    double rateBrokerageForTerm(const ApacMarineRenewalInput& in) const;
    double rateReserveByRoute(const ApacMarineRenewalInput& in) const;
    double rateLoadingByAge(const ApacMarineRenewalInput& in) const;
    double rateCommissionByRoute(const ApacMarineRenewalInput& in) const;
    double rateSurchargeForTerm(const ApacMarineRenewalInput& in) const;
    double rateReserveByClass(const ApacMarineRenewalInput& in) const;
    double rateLoadingForTerm(const ApacMarineRenewalInput& in) const;
    double rateCommissionByClass(const ApacMarineRenewalInput& in) const;
    double rateCommission(const ApacMarineRenewalInput& in) const;
    double rateLevyForPeril(const ApacMarineRenewalInput& in) const;
    std::vector<std::string> validate(const ApacMarineRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
