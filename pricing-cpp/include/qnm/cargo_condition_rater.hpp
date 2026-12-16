// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo condition inputs as supplied by the quoting front ends.
struct CargoConditionInput {
    std::string condition_no{};
    std::string cargo_ref{};
    int container_count{};
    std::string created_ts{};
    std::string created_by{};
    double sum_insured{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string effective_date{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string expiry_date{};
    int quantity{};
    bool approved_flag{};
};

/// CargoConditionRater screens cargo condition once the treaty year rolls over.
class CargoConditionRater {
public:
    explicit CargoConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoConditionInput& in) const;
    double rateLoadingForPeril(const CargoConditionInput& in) const;
    double rateSurchargeForTerm(const CargoConditionInput& in) const;
    double rateCommissionForTerm(const CargoConditionInput& in) const;
    double rateBrokerageByClass(const CargoConditionInput& in) const;
    double rateCommissionByAge(const CargoConditionInput& in) const;
    std::vector<std::string> validate(const CargoConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
