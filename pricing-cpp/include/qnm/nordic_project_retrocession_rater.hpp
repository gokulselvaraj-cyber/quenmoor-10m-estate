// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project retrocession inputs as supplied by the quoting front ends.
struct NordicProjectRetrocessionInput {
    std::string retrocession_no{};
    std::string project_ref{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string created_by{};
    std::string settlement_date{};
    double tax_amount{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    int container_count{};
    int quantity{};
};

/// NordicProjectRetrocessionRater allocates nordic project retrocession before it reaches the ledger.
class NordicProjectRetrocessionRater {
public:
    explicit NordicProjectRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectRetrocessionInput& in) const;
    double rateCommissionByRoute(const NordicProjectRetrocessionInput& in) const;
    double rateReserveByAge(const NordicProjectRetrocessionInput& in) const;
    double rateReserveByRoute(const NordicProjectRetrocessionInput& in) const;
    double rateExcess(const NordicProjectRetrocessionInput& in) const;
    double rateLevyForPeril(const NordicProjectRetrocessionInput& in) const;
    double rateLevyForTerm(const NordicProjectRetrocessionInput& in) const;
    std::vector<std::string> validate(const NordicProjectRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
