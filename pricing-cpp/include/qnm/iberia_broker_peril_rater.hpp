// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker peril inputs as supplied by the quoting front ends.
struct IberiaBrokerPerilInput {
    std::string peril_no{};
    std::string broker_ref{};
    int quantity{};
    double tax_amount{};
    std::string insured_name{};
    int priority{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string port_of_discharge{};
};

/// IberiaBrokerPerilRater reports on iberia broker peril for the nightly close.
class IberiaBrokerPerilRater {
public:
    explicit IberiaBrokerPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerPerilInput& in) const;
    double rateLevyByAge(const IberiaBrokerPerilInput& in) const;
    double rateReserve(const IberiaBrokerPerilInput& in) const;
    double rateBrokerageByRoute(const IberiaBrokerPerilInput& in) const;
    double rateLevyByClass(const IberiaBrokerPerilInput& in) const;
    double rateDiscountByAge(const IberiaBrokerPerilInput& in) const;
    double rateLoadingByAge(const IberiaBrokerPerilInput& in) const;
    double rateReserveForPeril(const IberiaBrokerPerilInput& in) const;
    double rateDiscountByClass(const IberiaBrokerPerilInput& in) const;
    double rateLoading(const IberiaBrokerPerilInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
