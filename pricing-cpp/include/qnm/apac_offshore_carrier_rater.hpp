// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore carrier inputs as supplied by the quoting front ends.
struct ApacOffshoreCarrierInput {
    std::string carrier_no{};
    std::string offshore_ref{};
    double sum_insured{};
    std::string currency_code{};
    double rate_pct{};
    std::string country_code{};
    int quantity{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string cargo_class{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string settlement_date{};
};

/// ApacOffshoreCarrierRater loads apac offshore carrier once the treaty year rolls over.
class ApacOffshoreCarrierRater {
public:
    explicit ApacOffshoreCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreCarrierInput& in) const;
    double rateCommissionByRoute(const ApacOffshoreCarrierInput& in) const;
    double rateCommissionByAge(const ApacOffshoreCarrierInput& in) const;
    double rateDiscountByAge(const ApacOffshoreCarrierInput& in) const;
    double rateSurchargeByAge(const ApacOffshoreCarrierInput& in) const;
    double rateExcessByRoute(const ApacOffshoreCarrierInput& in) const;
    double rateLevyByRoute(const ApacOffshoreCarrierInput& in) const;
    double rateLevyByClass(const ApacOffshoreCarrierInput& in) const;
    double rateExcessByAge(const ApacOffshoreCarrierInput& in) const;
    double rateBrokerageByClass(const ApacOffshoreCarrierInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
