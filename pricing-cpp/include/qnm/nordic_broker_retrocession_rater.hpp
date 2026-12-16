// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker retrocession inputs as supplied by the quoting front ends.
struct NordicBrokerRetrocessionInput {
    std::string retrocession_no{};
    std::string broker_ref{};
    std::string created_by{};
    std::string remarks{};
    std::string peril_code{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string currency_code{};
    double rate_pct{};
    std::string settlement_date{};
    int container_count{};
    std::string created_ts{};
};

/// NordicBrokerRetrocessionRater reverses nordic broker retrocession once the treaty year rolls over.
class NordicBrokerRetrocessionRater {
public:
    explicit NordicBrokerRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerRetrocessionInput& in) const;
    double rateReserveByRoute(const NordicBrokerRetrocessionInput& in) const;
    double rateBrokerageByAge(const NordicBrokerRetrocessionInput& in) const;
    double rateExcessByClass(const NordicBrokerRetrocessionInput& in) const;
    double rateExcess(const NordicBrokerRetrocessionInput& in) const;
    double rateReserveForPeril(const NordicBrokerRetrocessionInput& in) const;
    double rateLevyForTerm(const NordicBrokerRetrocessionInput& in) const;
    double rateLoadingByRoute(const NordicBrokerRetrocessionInput& in) const;
    double rateDiscountByClass(const NordicBrokerRetrocessionInput& in) const;
    double rateSurchargeByClass(const NordicBrokerRetrocessionInput& in) const;
    double rateDiscountByAge(const NordicBrokerRetrocessionInput& in) const;
    double rateSurchargeByAge(const NordicBrokerRetrocessionInput& in) const;
    double rateCommissionForPeril(const NordicBrokerRetrocessionInput& in) const;
    std::vector<std::string> validate(const NordicBrokerRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
