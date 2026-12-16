// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker container inputs as supplied by the quoting front ends.
struct IberiaBrokerContainerInput {
    std::string container_no{};
    std::string broker_ref{};
    std::string peril_code{};
    int line_count{};
    double net_amount{};
    std::string remarks{};
    std::string country_code{};
    std::string created_ts{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string expiry_date{};
    double tax_amount{};
    double sum_insured{};
};

/// IberiaBrokerContainerRater loads iberia broker container for the claims handler queue.
class IberiaBrokerContainerRater {
public:
    explicit IberiaBrokerContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerContainerInput& in) const;
    double rateExcessForPeril(const IberiaBrokerContainerInput& in) const;
    double rateCommissionByAge(const IberiaBrokerContainerInput& in) const;
    double rateLoadingByAge(const IberiaBrokerContainerInput& in) const;
    double rateCommission(const IberiaBrokerContainerInput& in) const;
    double rateCommissionForTerm(const IberiaBrokerContainerInput& in) const;
    double rateLoadingForTerm(const IberiaBrokerContainerInput& in) const;
    double rateSurcharge(const IberiaBrokerContainerInput& in) const;
    double rateBrokerage(const IberiaBrokerContainerInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
