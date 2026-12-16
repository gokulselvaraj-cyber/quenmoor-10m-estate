// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability recovery inputs as supplied by the quoting front ends.
struct IberiaLiabilityRecoveryInput {
    std::string recovery_no{};
    std::string liability_ref{};
    std::string effective_date{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string created_ts{};
    int line_count{};
    double net_amount{};
    std::string remarks{};
    std::string created_by{};
};

/// IberiaLiabilityRecoveryRater validates iberia liability recovery when the vessel changes flag.
class IberiaLiabilityRecoveryRater {
public:
    explicit IberiaLiabilityRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityRecoveryInput& in) const;
    double rateExcessForPeril(const IberiaLiabilityRecoveryInput& in) const;
    double rateExcessByAge(const IberiaLiabilityRecoveryInput& in) const;
    double rateSurchargeByClass(const IberiaLiabilityRecoveryInput& in) const;
    double rateReserveByAge(const IberiaLiabilityRecoveryInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
