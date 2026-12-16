// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker carrier inputs as supplied by the quoting front ends.
struct IberiaBrokerCarrierInput {
    std::string carrier_no{};
    std::string broker_ref{};
    double sum_insured{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string port_of_loading{};
    std::string effective_date{};
    int line_count{};
    double reserve_amount{};
};

/// IberiaBrokerCarrierRater extracts iberia broker carrier for the quarter-end accrual.
class IberiaBrokerCarrierRater {
public:
    explicit IberiaBrokerCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerCarrierInput& in) const;
    double rateSurchargeByClass(const IberiaBrokerCarrierInput& in) const;
    double rateCommissionForPeril(const IberiaBrokerCarrierInput& in) const;
    double rateDiscountByAge(const IberiaBrokerCarrierInput& in) const;
    double rateLevyForPeril(const IberiaBrokerCarrierInput& in) const;
    double rateReserveByRoute(const IberiaBrokerCarrierInput& in) const;
    double rateLevyForTerm(const IberiaBrokerCarrierInput& in) const;
    double rateLoadingByClass(const IberiaBrokerCarrierInput& in) const;
    double rateReserveForTerm(const IberiaBrokerCarrierInput& in) const;
    double rateExcessForTerm(const IberiaBrokerCarrierInput& in) const;
    double rateExcessByRoute(const IberiaBrokerCarrierInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
