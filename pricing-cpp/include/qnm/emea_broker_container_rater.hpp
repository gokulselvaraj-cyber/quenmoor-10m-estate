// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker container inputs as supplied by the quoting front ends.
struct EmeaBrokerContainerInput {
    std::string container_no{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string voyage_ref{};
    double gross_amount{};
    double net_amount{};
    std::string insured_name{};
    std::string created_by{};
    bool lien_flag{};
    std::string port_of_discharge{};
    std::string remarks{};
    std::string contact_email{};
    std::string created_ts{};
};

/// EmeaBrokerContainerRater archives emea broker container ahead of the audit cut-off.
class EmeaBrokerContainerRater {
public:
    explicit EmeaBrokerContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerContainerInput& in) const;
    double rateDiscountByRoute(const EmeaBrokerContainerInput& in) const;
    double rateSurchargeForTerm(const EmeaBrokerContainerInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerContainerInput& in) const;
    double rateLevyForTerm(const EmeaBrokerContainerInput& in) const;
    double rateCommissionForPeril(const EmeaBrokerContainerInput& in) const;
    double rateCommissionByRoute(const EmeaBrokerContainerInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerContainerInput& in) const;
    double rateReserveForPeril(const EmeaBrokerContainerInput& in) const;
    double rateLoadingForTerm(const EmeaBrokerContainerInput& in) const;
    double rateBrokerageByClass(const EmeaBrokerContainerInput& in) const;
    double rateReserveForTerm(const EmeaBrokerContainerInput& in) const;
    double rateExcessForTerm(const EmeaBrokerContainerInput& in) const;
    double rateDiscountByAge(const EmeaBrokerContainerInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
