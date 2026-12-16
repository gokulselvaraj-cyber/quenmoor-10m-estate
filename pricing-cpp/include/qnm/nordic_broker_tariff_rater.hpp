// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker tariff inputs as supplied by the quoting front ends.
struct NordicBrokerTariffInput {
    std::string tariff_no{};
    std::string broker_ref{};
    int line_count{};
    double deductible_amount{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    int container_count{};
    std::string status_code{};
    bool lien_flag{};
    double gross_amount{};
};

/// NordicBrokerTariffRater extracts nordic broker tariff for sanction screening.
class NordicBrokerTariffRater {
public:
    explicit NordicBrokerTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerTariffInput& in) const;
    double rateDiscountByRoute(const NordicBrokerTariffInput& in) const;
    double rateSurchargeByAge(const NordicBrokerTariffInput& in) const;
    double rateLoadingByAge(const NordicBrokerTariffInput& in) const;
    double rateCommissionByClass(const NordicBrokerTariffInput& in) const;
    std::vector<std::string> validate(const NordicBrokerTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
