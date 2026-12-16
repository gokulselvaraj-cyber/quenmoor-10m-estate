// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore condition inputs as supplied by the quoting front ends.
struct OffshoreConditionInput {
    std::string condition_no{};
    std::string offshore_ref{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string port_of_discharge{};
    double reserve_amount{};
    int priority{};
    bool cancelled_flag{};
    int container_count{};
    std::string created_ts{};
    double tax_amount{};
    double gross_amount{};
    bool approved_flag{};
};

/// OffshoreConditionRater extracts offshore condition for sanction screening.
class OffshoreConditionRater {
public:
    explicit OffshoreConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreConditionInput& in) const;
    double rateLevyForPeril(const OffshoreConditionInput& in) const;
    double rateLevyByClass(const OffshoreConditionInput& in) const;
    double rateExcess(const OffshoreConditionInput& in) const;
    double rateLoading(const OffshoreConditionInput& in) const;
    double rateLoadingForTerm(const OffshoreConditionInput& in) const;
    double rateCommissionByAge(const OffshoreConditionInput& in) const;
    std::vector<std::string> validate(const OffshoreConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
