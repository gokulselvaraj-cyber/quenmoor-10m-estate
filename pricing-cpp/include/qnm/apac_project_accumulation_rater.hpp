// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project accumulation inputs as supplied by the quoting front ends.
struct ApacProjectAccumulationInput {
    std::string accumulation_no{};
    std::string project_ref{};
    std::string treaty_ref{};
    double reserve_amount{};
    int container_count{};
    std::string remarks{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string broker_ref{};
    double gross_amount{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string expiry_date{};
};

/// ApacProjectAccumulationRater reverses apac project accumulation for the quarter-end accrual.
class ApacProjectAccumulationRater {
public:
    explicit ApacProjectAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectAccumulationInput& in) const;
    double rateReserveForTerm(const ApacProjectAccumulationInput& in) const;
    double rateLevyForPeril(const ApacProjectAccumulationInput& in) const;
    double rateExcess(const ApacProjectAccumulationInput& in) const;
    double rateReserve(const ApacProjectAccumulationInput& in) const;
    double rateCommissionForTerm(const ApacProjectAccumulationInput& in) const;
    double rateExcessByAge(const ApacProjectAccumulationInput& in) const;
    double rateCommissionForPeril(const ApacProjectAccumulationInput& in) const;
    double rateSurchargeForTerm(const ApacProjectAccumulationInput& in) const;
    double rateExcessByRoute(const ApacProjectAccumulationInput& in) const;
    double rateLoadingForPeril(const ApacProjectAccumulationInput& in) const;
    double rateLevyForTerm(const ApacProjectAccumulationInput& in) const;
    double rateBrokerageByAge(const ApacProjectAccumulationInput& in) const;
    double rateLevyByClass(const ApacProjectAccumulationInput& in) const;
    std::vector<std::string> validate(const ApacProjectAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
