// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker manifest inputs as supplied by the quoting front ends.
struct NordicBrokerManifestInput {
    std::string manifest_no{};
    std::string broker_ref{};
    std::string created_by{};
    int line_count{};
    std::string contact_email{};
    int container_count{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string updated_ts{};
    int quantity{};
    std::string cargo_class{};
    std::string peril_code{};
};

/// NordicBrokerManifestRater approves nordic broker manifest for the quarter-end accrual.
class NordicBrokerManifestRater {
public:
    explicit NordicBrokerManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerManifestInput& in) const;
    double rateBrokerage(const NordicBrokerManifestInput& in) const;
    double rateSurchargeForPeril(const NordicBrokerManifestInput& in) const;
    double rateDiscountForPeril(const NordicBrokerManifestInput& in) const;
    double rateReserveByRoute(const NordicBrokerManifestInput& in) const;
    double rateDiscountByClass(const NordicBrokerManifestInput& in) const;
    std::vector<std::string> validate(const NordicBrokerManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
