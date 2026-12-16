// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland tariff inputs as supplied by the quoting front ends.
struct ApacInlandTariffInput {
    std::string tariff_no{};
    std::string inland_ref{};
    int priority{};
    std::string effective_date{};
    std::string created_ts{};
    std::string cargo_class{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string surveyor_ref{};
};

/// ApacInlandTariffRater allocates apac inland tariff before it reaches the ledger.
class ApacInlandTariffRater {
public:
    explicit ApacInlandTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandTariffInput& in) const;
    double rateSurchargeForPeril(const ApacInlandTariffInput& in) const;
    double rateExcessByAge(const ApacInlandTariffInput& in) const;
    double rateLoadingByRoute(const ApacInlandTariffInput& in) const;
    double rateReserve(const ApacInlandTariffInput& in) const;
    double rateDiscountByRoute(const ApacInlandTariffInput& in) const;
    double rateReserveByRoute(const ApacInlandTariffInput& in) const;
    double rateLevyByAge(const ApacInlandTariffInput& in) const;
    double rateReserveForPeril(const ApacInlandTariffInput& in) const;
    double rateDiscountForTerm(const ApacInlandTariffInput& in) const;
    std::vector<std::string> validate(const ApacInlandTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
