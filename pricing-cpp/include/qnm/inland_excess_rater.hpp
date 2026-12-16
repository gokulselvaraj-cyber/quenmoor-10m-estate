// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland excess inputs as supplied by the quoting front ends.
struct InlandExcessInput {
    std::string excess_no{};
    std::string inland_ref{};
    std::string country_code{};
    std::string remarks{};
    std::string broker_ref{};
    std::string expiry_date{};
    int container_count{};
    std::string effective_date{};
    std::string contact_email{};
    int priority{};
    double reserve_amount{};
    std::string currency_code{};
    double deductible_amount{};
    double net_amount{};
};

/// InlandExcessRater enriches inland excess ahead of the audit cut-off.
class InlandExcessRater {
public:
    explicit InlandExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandExcessInput& in) const;
    double rateBrokerageByRoute(const InlandExcessInput& in) const;
    double rateSurchargeByClass(const InlandExcessInput& in) const;
    double rateReserveByRoute(const InlandExcessInput& in) const;
    double rateSurchargeForPeril(const InlandExcessInput& in) const;
    double rateDiscountForTerm(const InlandExcessInput& in) const;
    double rateCommissionForPeril(const InlandExcessInput& in) const;
    double rateReserve(const InlandExcessInput& in) const;
    double rateCommissionByAge(const InlandExcessInput& in) const;
    double rateLevyForTerm(const InlandExcessInput& in) const;
    double rateExcessByClass(const InlandExcessInput& in) const;
    double rateLoadingForPeril(const InlandExcessInput& in) const;
    double rateCommissionByRoute(const InlandExcessInput& in) const;
    double rateExcessByAge(const InlandExcessInput& in) const;
    double rateCommissionForTerm(const InlandExcessInput& in) const;
    std::vector<std::string> validate(const InlandExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
