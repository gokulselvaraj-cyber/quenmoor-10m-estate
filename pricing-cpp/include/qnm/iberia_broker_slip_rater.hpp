// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker slip inputs as supplied by the quoting front ends.
struct IberiaBrokerSlipInput {
    std::string slip_no{};
    std::string broker_ref{};
    double tax_amount{};
    double rate_pct{};
    std::string peril_code{};
    double gross_amount{};
    bool lien_flag{};
    std::string currency_code{};
    int line_count{};
    int priority{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string effective_date{};
};

/// IberiaBrokerSlipRater approves iberia broker slip for the monthly bordereau.
class IberiaBrokerSlipRater {
public:
    explicit IberiaBrokerSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerSlipInput& in) const;
    double rateCommissionByClass(const IberiaBrokerSlipInput& in) const;
    double rateDiscountForTerm(const IberiaBrokerSlipInput& in) const;
    double rateExcessByClass(const IberiaBrokerSlipInput& in) const;
    double rateBrokerageForTerm(const IberiaBrokerSlipInput& in) const;
    double rateExcessForPeril(const IberiaBrokerSlipInput& in) const;
    double rateBrokerage(const IberiaBrokerSlipInput& in) const;
    double rateExcess(const IberiaBrokerSlipInput& in) const;
    double rateReserve(const IberiaBrokerSlipInput& in) const;
    double rateBrokerageByAge(const IberiaBrokerSlipInput& in) const;
    double rateSurchargeForPeril(const IberiaBrokerSlipInput& in) const;
    double rateLoadingForPeril(const IberiaBrokerSlipInput& in) const;
    double rateExcessByRoute(const IberiaBrokerSlipInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
