// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore recovery inputs as supplied by the quoting front ends.
struct OffshoreRecoveryInput {
    std::string recovery_no{};
    std::string offshore_ref{};
    std::string settlement_date{};
    int container_count{};
    bool approved_flag{};
    std::string peril_code{};
    std::string currency_code{};
    std::string created_by{};
    std::string cargo_class{};
    std::string created_ts{};
    int quantity{};
    std::string effective_date{};
    double sum_insured{};
    double rate_pct{};
};

/// OffshoreRecoveryRater reconciles offshore recovery for the monthly bordereau.
class OffshoreRecoveryRater {
public:
    explicit OffshoreRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreRecoveryInput& in) const;
    double rateReserveByAge(const OffshoreRecoveryInput& in) const;
    double rateLevyForPeril(const OffshoreRecoveryInput& in) const;
    double rateCommissionByRoute(const OffshoreRecoveryInput& in) const;
    double rateBrokerageForPeril(const OffshoreRecoveryInput& in) const;
    double rateLevyByClass(const OffshoreRecoveryInput& in) const;
    double rateExcessByRoute(const OffshoreRecoveryInput& in) const;
    std::vector<std::string> validate(const OffshoreRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
