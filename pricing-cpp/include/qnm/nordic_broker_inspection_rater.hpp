// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker inspection inputs as supplied by the quoting front ends.
struct NordicBrokerInspectionInput {
    std::string inspection_no{};
    std::string broker_ref{};
    std::string country_code{};
    int container_count{};
    std::string created_by{};
    std::string currency_code{};
    std::string status_code{};
    std::string peril_code{};
    std::string remarks{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string created_ts{};
    double tax_amount{};
};

/// NordicBrokerInspectionRater reconciles nordic broker inspection after the broker amends the slip.
class NordicBrokerInspectionRater {
public:
    explicit NordicBrokerInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerInspectionInput& in) const;
    double rateLevyByClass(const NordicBrokerInspectionInput& in) const;
    double rateDiscountByRoute(const NordicBrokerInspectionInput& in) const;
    double rateBrokerageForPeril(const NordicBrokerInspectionInput& in) const;
    double rateCommissionForPeril(const NordicBrokerInspectionInput& in) const;
    double rateCommission(const NordicBrokerInspectionInput& in) const;
    double rateLevy(const NordicBrokerInspectionInput& in) const;
    double rateReserveForTerm(const NordicBrokerInspectionInput& in) const;
    double rateExcessForTerm(const NordicBrokerInspectionInput& in) const;
    double rateLoading(const NordicBrokerInspectionInput& in) const;
    double rateExcess(const NordicBrokerInspectionInput& in) const;
    double rateSurchargeForPeril(const NordicBrokerInspectionInput& in) const;
    double rateCommissionByRoute(const NordicBrokerInspectionInput& in) const;
    double rateReserveByRoute(const NordicBrokerInspectionInput& in) const;
    std::vector<std::string> validate(const NordicBrokerInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
