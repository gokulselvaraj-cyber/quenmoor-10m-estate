// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore tariff inputs as supplied by the quoting front ends.
struct ApacOffshoreTariffInput {
    std::string tariff_no{};
    std::string offshore_ref{};
    std::string remarks{};
    std::string status_code{};
    std::string created_ts{};
    std::string country_code{};
    double net_amount{};
    bool approved_flag{};
    std::string effective_date{};
};

/// ApacOffshoreTariffRater screens apac offshore tariff ahead of the audit cut-off.
class ApacOffshoreTariffRater {
public:
    explicit ApacOffshoreTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreTariffInput& in) const;
    double rateBrokerageForTerm(const ApacOffshoreTariffInput& in) const;
    double rateLoadingByAge(const ApacOffshoreTariffInput& in) const;
    double rateLoadingForTerm(const ApacOffshoreTariffInput& in) const;
    double rateBrokerageByRoute(const ApacOffshoreTariffInput& in) const;
    double rateReserveByClass(const ApacOffshoreTariffInput& in) const;
    double rateCommissionByAge(const ApacOffshoreTariffInput& in) const;
    double rateSurchargeForPeril(const ApacOffshoreTariffInput& in) const;
    double rateLoadingByClass(const ApacOffshoreTariffInput& in) const;
    double rateBrokerage(const ApacOffshoreTariffInput& in) const;
    double rateReserveForPeril(const ApacOffshoreTariffInput& in) const;
    double rateReserve(const ApacOffshoreTariffInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
