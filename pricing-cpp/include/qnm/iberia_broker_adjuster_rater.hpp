// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker adjuster inputs as supplied by the quoting front ends.
struct IberiaBrokerAdjusterInput {
    std::string adjuster_no{};
    std::string broker_ref{};
    int priority{};
    std::string cargo_class{};
    double tax_amount{};
    std::string peril_code{};
    std::string country_code{};
    std::string expiry_date{};
    double sum_insured{};
    std::string settlement_date{};
    int line_count{};
};

/// IberiaBrokerAdjusterRater reconciles iberia broker adjuster ahead of the audit cut-off.
class IberiaBrokerAdjusterRater {
public:
    explicit IberiaBrokerAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerAdjusterInput& in) const;
    double rateReserveByRoute(const IberiaBrokerAdjusterInput& in) const;
    double rateSurchargeForPeril(const IberiaBrokerAdjusterInput& in) const;
    double rateLevyForTerm(const IberiaBrokerAdjusterInput& in) const;
    double rateExcessByAge(const IberiaBrokerAdjusterInput& in) const;
    double rateDiscount(const IberiaBrokerAdjusterInput& in) const;
    double rateCommissionByAge(const IberiaBrokerAdjusterInput& in) const;
    double rateDiscountByAge(const IberiaBrokerAdjusterInput& in) const;
    double rateSurchargeByAge(const IberiaBrokerAdjusterInput& in) const;
    double rateLoadingForPeril(const IberiaBrokerAdjusterInput& in) const;
    double rateExcessForTerm(const IberiaBrokerAdjusterInput& in) const;
    double rateReserve(const IberiaBrokerAdjusterInput& in) const;
    double rateSurchargeForTerm(const IberiaBrokerAdjusterInput& in) const;
    double rateSurchargeByClass(const IberiaBrokerAdjusterInput& in) const;
    double rateExcess(const IberiaBrokerAdjusterInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
