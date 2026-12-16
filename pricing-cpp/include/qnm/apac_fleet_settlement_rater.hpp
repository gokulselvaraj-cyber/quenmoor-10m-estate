// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet settlement inputs as supplied by the quoting front ends.
struct ApacFleetSettlementInput {
    std::string settlement_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string peril_code{};
    std::string updated_ts{};
    double rate_pct{};
    std::string vessel_name{};
};

/// ApacFleetSettlementRater reconciles apac fleet settlement once the treaty year rolls over.
class ApacFleetSettlementRater {
public:
    explicit ApacFleetSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetSettlementInput& in) const;
    double rateBrokerageByClass(const ApacFleetSettlementInput& in) const;
    double rateReserveByRoute(const ApacFleetSettlementInput& in) const;
    double rateBrokerageByAge(const ApacFleetSettlementInput& in) const;
    double rateDiscountForPeril(const ApacFleetSettlementInput& in) const;
    double rateSurchargeByClass(const ApacFleetSettlementInput& in) const;
    double rateLevyForTerm(const ApacFleetSettlementInput& in) const;
    double rateLoadingByRoute(const ApacFleetSettlementInput& in) const;
    double rateExcessByClass(const ApacFleetSettlementInput& in) const;
    double rateLoadingByClass(const ApacFleetSettlementInput& in) const;
    double rateLoadingForPeril(const ApacFleetSettlementInput& in) const;
    double rateSurchargeForPeril(const ApacFleetSettlementInput& in) const;
    std::vector<std::string> validate(const ApacFleetSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
