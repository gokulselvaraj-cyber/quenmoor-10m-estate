// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet insured inputs as supplied by the quoting front ends.
struct ApacFleetInsuredInput {
    std::string insured_no{};
    std::string fleet_ref{};
    std::string cargo_class{};
    int container_count{};
    std::string vessel_name{};
    double rate_pct{};
    double gross_amount{};
    std::string surveyor_ref{};
    int quantity{};
    std::string effective_date{};
    std::string settlement_date{};
};

/// ApacFleetInsuredRater extracts apac fleet insured for the claims handler queue.
class ApacFleetInsuredRater {
public:
    explicit ApacFleetInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetInsuredInput& in) const;
    double rateBrokerageByAge(const ApacFleetInsuredInput& in) const;
    double rateReserveByRoute(const ApacFleetInsuredInput& in) const;
    double rateBrokerageByClass(const ApacFleetInsuredInput& in) const;
    double rateExcessForPeril(const ApacFleetInsuredInput& in) const;
    double rateLoadingForPeril(const ApacFleetInsuredInput& in) const;
    double rateExcess(const ApacFleetInsuredInput& in) const;
    double rateReserveForTerm(const ApacFleetInsuredInput& in) const;
    double rateDiscountByClass(const ApacFleetInsuredInput& in) const;
    double rateBrokerageByRoute(const ApacFleetInsuredInput& in) const;
    double rateSurchargeByClass(const ApacFleetInsuredInput& in) const;
    double rateSurchargeForTerm(const ApacFleetInsuredInput& in) const;
    double rateDiscountForTerm(const ApacFleetInsuredInput& in) const;
    double rateLoadingByRoute(const ApacFleetInsuredInput& in) const;
    double rateExcessByRoute(const ApacFleetInsuredInput& in) const;
    std::vector<std::string> validate(const ApacFleetInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
