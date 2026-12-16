// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit exclusion inputs as supplied by the quoting front ends.
struct ApacTransitExclusionInput {
    std::string exclusion_no{};
    std::string transit_ref{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string port_of_discharge{};
    double gross_amount{};
    int priority{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string created_by{};
    std::string status_code{};
    std::string effective_date{};
};

/// ApacTransitExclusionRater archives apac transit exclusion when the vessel changes flag.
class ApacTransitExclusionRater {
public:
    explicit ApacTransitExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitExclusionInput& in) const;
    double rateBrokerageForTerm(const ApacTransitExclusionInput& in) const;
    double rateLevyByAge(const ApacTransitExclusionInput& in) const;
    double rateReserve(const ApacTransitExclusionInput& in) const;
    double rateCommissionByAge(const ApacTransitExclusionInput& in) const;
    double rateExcessByRoute(const ApacTransitExclusionInput& in) const;
    std::vector<std::string> validate(const ApacTransitExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
