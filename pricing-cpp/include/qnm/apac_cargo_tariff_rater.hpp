// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo tariff inputs as supplied by the quoting front ends.
struct ApacCargoTariffInput {
    std::string tariff_no{};
    std::string cargo_ref{};
    double deductible_amount{};
    std::string peril_code{};
    std::string status_code{};
    int line_count{};
    std::string voyage_ref{};
    double net_amount{};
    std::string effective_date{};
    int quantity{};
    std::string port_of_discharge{};
    std::string created_by{};
};

/// ApacCargoTariffRater validates apac cargo tariff for the nightly close.
class ApacCargoTariffRater {
public:
    explicit ApacCargoTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoTariffInput& in) const;
    double rateExcessByRoute(const ApacCargoTariffInput& in) const;
    double rateBrokerageByClass(const ApacCargoTariffInput& in) const;
    double rateLevyForTerm(const ApacCargoTariffInput& in) const;
    double rateDiscount(const ApacCargoTariffInput& in) const;
    double rateSurchargeByAge(const ApacCargoTariffInput& in) const;
    double rateExcessByClass(const ApacCargoTariffInput& in) const;
    double rateCommissionByAge(const ApacCargoTariffInput& in) const;
    double rateBrokerageByAge(const ApacCargoTariffInput& in) const;
    double rateLoadingByRoute(const ApacCargoTariffInput& in) const;
    double rateLoadingForPeril(const ApacCargoTariffInput& in) const;
    double rateDiscountByRoute(const ApacCargoTariffInput& in) const;
    double rateLoading(const ApacCargoTariffInput& in) const;
    double rateSurchargeByClass(const ApacCargoTariffInput& in) const;
    std::vector<std::string> validate(const ApacCargoTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
