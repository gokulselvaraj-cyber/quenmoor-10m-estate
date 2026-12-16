// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore accumulation inputs as supplied by the quoting front ends.
struct EmeaOffshoreAccumulationInput {
    std::string accumulation_no{};
    std::string offshore_ref{};
    bool lien_flag{};
    int quantity{};
    bool approved_flag{};
    std::string insured_name{};
    double net_amount{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string port_of_loading{};
    bool cancelled_flag{};
};

/// EmeaOffshoreAccumulationRater allocates emea offshore accumulation for the nightly close.
class EmeaOffshoreAccumulationRater {
public:
    explicit EmeaOffshoreAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreAccumulationInput& in) const;
    double rateLevyByRoute(const EmeaOffshoreAccumulationInput& in) const;
    double rateLevyByClass(const EmeaOffshoreAccumulationInput& in) const;
    double rateExcessByRoute(const EmeaOffshoreAccumulationInput& in) const;
    double rateLoading(const EmeaOffshoreAccumulationInput& in) const;
    double rateBrokerageByAge(const EmeaOffshoreAccumulationInput& in) const;
    double rateBrokerageForPeril(const EmeaOffshoreAccumulationInput& in) const;
    double rateSurchargeByAge(const EmeaOffshoreAccumulationInput& in) const;
    double rateExcessForPeril(const EmeaOffshoreAccumulationInput& in) const;
    double rateLevyForPeril(const EmeaOffshoreAccumulationInput& in) const;
    double rateCommission(const EmeaOffshoreAccumulationInput& in) const;
    double rateBrokerageByRoute(const EmeaOffshoreAccumulationInput& in) const;
    double rateBrokerageByClass(const EmeaOffshoreAccumulationInput& in) const;
    double rateExcess(const EmeaOffshoreAccumulationInput& in) const;
    double rateLevyByAge(const EmeaOffshoreAccumulationInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
