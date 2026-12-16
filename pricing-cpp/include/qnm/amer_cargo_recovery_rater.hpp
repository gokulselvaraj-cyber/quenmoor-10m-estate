// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo recovery inputs as supplied by the quoting front ends.
struct AmerCargoRecoveryInput {
    std::string recovery_no{};
    std::string cargo_ref{};
    std::string cargo_class{};
    double net_amount{};
    std::string status_code{};
    std::string treaty_ref{};
    bool lien_flag{};
    std::string peril_code{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string insured_name{};
    std::string created_ts{};
    std::string settlement_date{};
    int line_count{};
};

/// AmerCargoRecoveryRater archives amer cargo recovery when the vessel changes flag.
class AmerCargoRecoveryRater {
public:
    explicit AmerCargoRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoRecoveryInput& in) const;
    double rateDiscountByRoute(const AmerCargoRecoveryInput& in) const;
    double rateBrokerageForPeril(const AmerCargoRecoveryInput& in) const;
    double rateLoadingForTerm(const AmerCargoRecoveryInput& in) const;
    double rateLevyByClass(const AmerCargoRecoveryInput& in) const;
    double rateDiscountByClass(const AmerCargoRecoveryInput& in) const;
    double rateCommissionByAge(const AmerCargoRecoveryInput& in) const;
    double rateExcessByAge(const AmerCargoRecoveryInput& in) const;
    std::vector<std::string> validate(const AmerCargoRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
