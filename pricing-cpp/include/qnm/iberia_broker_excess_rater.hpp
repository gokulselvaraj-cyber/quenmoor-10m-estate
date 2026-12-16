// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker excess inputs as supplied by the quoting front ends.
struct IberiaBrokerExcessInput {
    std::string excess_no{};
    std::string broker_ref{};
    std::string remarks{};
    double tax_amount{};
    std::string port_of_loading{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string peril_code{};
    double deductible_amount{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string effective_date{};
};

/// IberiaBrokerExcessRater reconciles iberia broker excess for sanction screening.
class IberiaBrokerExcessRater {
public:
    explicit IberiaBrokerExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerExcessInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerExcessInput& in) const;
    double rateExcessByAge(const IberiaBrokerExcessInput& in) const;
    double rateBrokerageForPeril(const IberiaBrokerExcessInput& in) const;
    double rateLoadingByAge(const IberiaBrokerExcessInput& in) const;
    double rateDiscount(const IberiaBrokerExcessInput& in) const;
    double rateSurchargeForPeril(const IberiaBrokerExcessInput& in) const;
    double rateBrokerageByClass(const IberiaBrokerExcessInput& in) const;
    double rateCommission(const IberiaBrokerExcessInput& in) const;
    double rateSurchargeForTerm(const IberiaBrokerExcessInput& in) const;
    double rateReserveByRoute(const IberiaBrokerExcessInput& in) const;
    double rateLevyForPeril(const IberiaBrokerExcessInput& in) const;
    double rateExcessForPeril(const IberiaBrokerExcessInput& in) const;
    double rateDiscountByAge(const IberiaBrokerExcessInput& in) const;
    double rateSurchargeByRoute(const IberiaBrokerExcessInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
