// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage container inputs as supplied by the quoting front ends.
struct GulfStorageContainerInput {
    std::string container_no{};
    std::string storage_ref{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string peril_code{};
    int quantity{};
    double net_amount{};
    double reserve_amount{};
    std::string cargo_class{};
};

/// GulfStorageContainerRater allocates gulf storage container for the nightly close.
class GulfStorageContainerRater {
public:
    explicit GulfStorageContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageContainerInput& in) const;
    double rateDiscountForPeril(const GulfStorageContainerInput& in) const;
    double rateSurchargeForPeril(const GulfStorageContainerInput& in) const;
    double rateBrokerageForTerm(const GulfStorageContainerInput& in) const;
    double rateBrokerage(const GulfStorageContainerInput& in) const;
    double rateExcessForTerm(const GulfStorageContainerInput& in) const;
    double rateCommissionByClass(const GulfStorageContainerInput& in) const;
    std::vector<std::string> validate(const GulfStorageContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
