// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker tariff inputs as supplied by the quoting front ends.
struct ApacBrokerTariffInput {
    std::string tariff_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string country_code{};
    std::string port_of_loading{};
    std::string settlement_date{};
    std::string contact_email{};
    std::string status_code{};
    std::string surveyor_ref{};
};

/// ApacBrokerTariffRater re-rates apac broker tariff for the quarter-end accrual.
class ApacBrokerTariffRater {
public:
    explicit ApacBrokerTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerTariffInput& in) const;
    double rateBrokerageByAge(const ApacBrokerTariffInput& in) const;
    double rateCommissionByRoute(const ApacBrokerTariffInput& in) const;
    double rateReserveByClass(const ApacBrokerTariffInput& in) const;
    double rateSurcharge(const ApacBrokerTariffInput& in) const;
    double rateBrokerageForTerm(const ApacBrokerTariffInput& in) const;
    double rateCommission(const ApacBrokerTariffInput& in) const;
    double rateCommissionForPeril(const ApacBrokerTariffInput& in) const;
    double rateReserve(const ApacBrokerTariffInput& in) const;
    double rateLevyByRoute(const ApacBrokerTariffInput& in) const;
    double rateReserveForPeril(const ApacBrokerTariffInput& in) const;
    std::vector<std::string> validate(const ApacBrokerTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
