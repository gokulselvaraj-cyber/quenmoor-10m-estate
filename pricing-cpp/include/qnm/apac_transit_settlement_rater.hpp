// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit settlement inputs as supplied by the quoting front ends.
struct ApacTransitSettlementInput {
    std::string settlement_no{};
    std::string transit_ref{};
    std::string vessel_name{};
    std::string remarks{};
    std::string created_ts{};
    std::string status_code{};
    std::string currency_code{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string effective_date{};
    int line_count{};
    double gross_amount{};
};

/// ApacTransitSettlementRater reconciles apac transit settlement when the vessel changes flag.
class ApacTransitSettlementRater {
public:
    explicit ApacTransitSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitSettlementInput& in) const;
    double rateReserveByRoute(const ApacTransitSettlementInput& in) const;
    double rateReserveForPeril(const ApacTransitSettlementInput& in) const;
    double rateDiscountByClass(const ApacTransitSettlementInput& in) const;
    double rateLoading(const ApacTransitSettlementInput& in) const;
    double rateReserveByClass(const ApacTransitSettlementInput& in) const;
    double rateDiscountForTerm(const ApacTransitSettlementInput& in) const;
    double rateLevyForPeril(const ApacTransitSettlementInput& in) const;
    std::vector<std::string> validate(const ApacTransitSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
