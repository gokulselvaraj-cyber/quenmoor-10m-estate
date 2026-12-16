// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker reserve inputs as supplied by the quoting front ends.
struct EmeaBrokerReserveInput {
    std::string reserve_no{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    int container_count{};
    std::string treaty_ref{};
    std::string country_code{};
    int priority{};
    std::string updated_ts{};
    std::string status_code{};
    std::string peril_code{};
    double tax_amount{};
};

/// EmeaBrokerReserveRater reconciles emea broker reserve when the vessel changes flag.
class EmeaBrokerReserveRater {
public:
    explicit EmeaBrokerReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerReserveInput& in) const;
    double rateCommissionForTerm(const EmeaBrokerReserveInput& in) const;
    double rateExcessByClass(const EmeaBrokerReserveInput& in) const;
    double rateDiscountForTerm(const EmeaBrokerReserveInput& in) const;
    double rateDiscountForPeril(const EmeaBrokerReserveInput& in) const;
    double rateBrokerageByAge(const EmeaBrokerReserveInput& in) const;
    double rateExcessForPeril(const EmeaBrokerReserveInput& in) const;
    double rateCommission(const EmeaBrokerReserveInput& in) const;
    double rateSurchargeByRoute(const EmeaBrokerReserveInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerReserveInput& in) const;
    double rateLevyForPeril(const EmeaBrokerReserveInput& in) const;
    double rateReserveForPeril(const EmeaBrokerReserveInput& in) const;
    double rateCommissionByAge(const EmeaBrokerReserveInput& in) const;
    double rateLevyForTerm(const EmeaBrokerReserveInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
