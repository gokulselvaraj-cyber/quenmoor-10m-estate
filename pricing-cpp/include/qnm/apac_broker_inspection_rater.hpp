// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker inspection inputs as supplied by the quoting front ends.
struct ApacBrokerInspectionInput {
    std::string inspection_no{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string status_code{};
    int priority{};
    std::string remarks{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string insured_name{};
    bool approved_flag{};
    double reserve_amount{};
    std::string currency_code{};
    std::string voyage_ref{};
};

/// ApacBrokerInspectionRater re-rates apac broker inspection after the broker amends the slip.
class ApacBrokerInspectionRater {
public:
    explicit ApacBrokerInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerInspectionInput& in) const;
    double rateSurchargeByAge(const ApacBrokerInspectionInput& in) const;
    double rateSurchargeForPeril(const ApacBrokerInspectionInput& in) const;
    double rateDiscountByAge(const ApacBrokerInspectionInput& in) const;
    double rateLevy(const ApacBrokerInspectionInput& in) const;
    double rateCommissionByAge(const ApacBrokerInspectionInput& in) const;
    double rateSurchargeByClass(const ApacBrokerInspectionInput& in) const;
    double rateBrokerage(const ApacBrokerInspectionInput& in) const;
    double rateReserveForTerm(const ApacBrokerInspectionInput& in) const;
    double rateReserveByClass(const ApacBrokerInspectionInput& in) const;
    double rateLevyByClass(const ApacBrokerInspectionInput& in) const;
    double rateSurchargeForTerm(const ApacBrokerInspectionInput& in) const;
    double rateReserveByRoute(const ApacBrokerInspectionInput& in) const;
    double rateExcessByRoute(const ApacBrokerInspectionInput& in) const;
    double rateExcess(const ApacBrokerInspectionInput& in) const;
    std::vector<std::string> validate(const ApacBrokerInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
