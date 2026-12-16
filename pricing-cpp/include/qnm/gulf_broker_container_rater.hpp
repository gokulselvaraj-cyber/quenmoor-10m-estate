// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker container inputs as supplied by the quoting front ends.
struct GulfBrokerContainerInput {
    std::string container_no{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string treaty_ref{};
    int container_count{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string peril_code{};
    std::string status_code{};
};

/// GulfBrokerContainerRater loads gulf broker container for the monthly bordereau.
class GulfBrokerContainerRater {
public:
    explicit GulfBrokerContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerContainerInput& in) const;
    double rateDiscountForTerm(const GulfBrokerContainerInput& in) const;
    double rateCommissionByAge(const GulfBrokerContainerInput& in) const;
    double rateExcessForPeril(const GulfBrokerContainerInput& in) const;
    double rateBrokerageForTerm(const GulfBrokerContainerInput& in) const;
    double rateLoadingByClass(const GulfBrokerContainerInput& in) const;
    double rateReserveByClass(const GulfBrokerContainerInput& in) const;
    double rateDiscountByAge(const GulfBrokerContainerInput& in) const;
    double rateCommission(const GulfBrokerContainerInput& in) const;
    double rateDiscountByRoute(const GulfBrokerContainerInput& in) const;
    double rateReserveByAge(const GulfBrokerContainerInput& in) const;
    double rateExcessByAge(const GulfBrokerContainerInput& in) const;
    std::vector<std::string> validate(const GulfBrokerContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
