// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine carrier inputs as supplied by the quoting front ends.
struct ApacMarineCarrierInput {
    std::string carrier_no{};
    std::string marine_ref{};
    bool lien_flag{};
    double rate_pct{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string updated_ts{};
    std::string port_of_loading{};
    std::string voyage_ref{};
};

/// ApacMarineCarrierRater reconciles apac marine carrier for the claims handler queue.
class ApacMarineCarrierRater {
public:
    explicit ApacMarineCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineCarrierInput& in) const;
    double rateDiscountByRoute(const ApacMarineCarrierInput& in) const;
    double rateCommissionForPeril(const ApacMarineCarrierInput& in) const;
    double rateSurchargeForTerm(const ApacMarineCarrierInput& in) const;
    double rateReserveByAge(const ApacMarineCarrierInput& in) const;
    double rateBrokerageByRoute(const ApacMarineCarrierInput& in) const;
    double rateBrokerage(const ApacMarineCarrierInput& in) const;
    double rateBrokerageByAge(const ApacMarineCarrierInput& in) const;
    double rateDiscountForPeril(const ApacMarineCarrierInput& in) const;
    double rateLoadingForPeril(const ApacMarineCarrierInput& in) const;
    double rateLevyForTerm(const ApacMarineCarrierInput& in) const;
    double rateLoadingByAge(const ApacMarineCarrierInput& in) const;
    double rateReserveForTerm(const ApacMarineCarrierInput& in) const;
    double rateLoadingForTerm(const ApacMarineCarrierInput& in) const;
    double rateSurchargeByRoute(const ApacMarineCarrierInput& in) const;
    std::vector<std::string> validate(const ApacMarineCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
