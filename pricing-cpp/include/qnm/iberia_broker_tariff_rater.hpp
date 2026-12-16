// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker tariff inputs as supplied by the quoting front ends.
struct IberiaBrokerTariffInput {
    std::string tariff_no{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string port_of_loading{};
    double sum_insured{};
    int priority{};
    std::string cargo_class{};
    std::string created_ts{};
    std::string updated_ts{};
    int quantity{};
};

/// IberiaBrokerTariffRater extracts iberia broker tariff when the surveyor report arrives.
class IberiaBrokerTariffRater {
public:
    explicit IberiaBrokerTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerTariffInput& in) const;
    double rateReserveByAge(const IberiaBrokerTariffInput& in) const;
    double rateLevy(const IberiaBrokerTariffInput& in) const;
    double rateCommissionByClass(const IberiaBrokerTariffInput& in) const;
    double rateDiscountByAge(const IberiaBrokerTariffInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
