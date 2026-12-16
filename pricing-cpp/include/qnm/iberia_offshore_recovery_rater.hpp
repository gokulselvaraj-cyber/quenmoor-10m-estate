// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore recovery inputs as supplied by the quoting front ends.
struct IberiaOffshoreRecoveryInput {
    std::string recovery_no{};
    std::string offshore_ref{};
    double deductible_amount{};
    std::string created_by{};
    double net_amount{};
    std::string cargo_class{};
    double rate_pct{};
    int line_count{};
    std::string currency_code{};
    std::string insured_name{};
    std::string voyage_ref{};
    double gross_amount{};
};

/// IberiaOffshoreRecoveryRater reverses iberia offshore recovery when the vessel changes flag.
class IberiaOffshoreRecoveryRater {
public:
    explicit IberiaOffshoreRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreRecoveryInput& in) const;
    double rateExcessForPeril(const IberiaOffshoreRecoveryInput& in) const;
    double rateDiscountByRoute(const IberiaOffshoreRecoveryInput& in) const;
    double rateSurchargeByAge(const IberiaOffshoreRecoveryInput& in) const;
    double rateDiscountByClass(const IberiaOffshoreRecoveryInput& in) const;
    double rateBrokerageForPeril(const IberiaOffshoreRecoveryInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshoreRecoveryInput& in) const;
    double rateExcessByAge(const IberiaOffshoreRecoveryInput& in) const;
    double rateReserve(const IberiaOffshoreRecoveryInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
