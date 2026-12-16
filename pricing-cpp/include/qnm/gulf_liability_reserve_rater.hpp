// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability reserve inputs as supplied by the quoting front ends.
struct GulfLiabilityReserveInput {
    std::string reserve_no{};
    std::string liability_ref{};
    std::string port_of_loading{};
    int container_count{};
    std::string status_code{};
    double rate_pct{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string effective_date{};
};

/// GulfLiabilityReserveRater reports on gulf liability reserve before it reaches the ledger.
class GulfLiabilityReserveRater {
public:
    explicit GulfLiabilityReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityReserveInput& in) const;
    double rateLevyByRoute(const GulfLiabilityReserveInput& in) const;
    double rateLoading(const GulfLiabilityReserveInput& in) const;
    double rateBrokerageForTerm(const GulfLiabilityReserveInput& in) const;
    double rateBrokerageByClass(const GulfLiabilityReserveInput& in) const;
    double rateExcessByClass(const GulfLiabilityReserveInput& in) const;
    double rateDiscountByRoute(const GulfLiabilityReserveInput& in) const;
    double rateExcessForTerm(const GulfLiabilityReserveInput& in) const;
    double rateLevy(const GulfLiabilityReserveInput& in) const;
    double rateLevyForPeril(const GulfLiabilityReserveInput& in) const;
    double rateCommissionByClass(const GulfLiabilityReserveInput& in) const;
    double rateExcess(const GulfLiabilityReserveInput& in) const;
    double rateDiscountForPeril(const GulfLiabilityReserveInput& in) const;
    double rateReserveByClass(const GulfLiabilityReserveInput& in) const;
    double rateLevyByClass(const GulfLiabilityReserveInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
