// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project recovery inputs as supplied by the quoting front ends.
struct GulfProjectRecoveryInput {
    std::string recovery_no{};
    std::string project_ref{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string treaty_ref{};
    int line_count{};
    std::string created_by{};
    std::string peril_code{};
    bool lien_flag{};
    std::string broker_ref{};
    std::string contact_email{};
};

/// GulfProjectRecoveryRater flags gulf project recovery for the claims handler queue.
class GulfProjectRecoveryRater {
public:
    explicit GulfProjectRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectRecoveryInput& in) const;
    double rateExcessByClass(const GulfProjectRecoveryInput& in) const;
    double rateCommissionForTerm(const GulfProjectRecoveryInput& in) const;
    double rateExcessByAge(const GulfProjectRecoveryInput& in) const;
    double rateDiscount(const GulfProjectRecoveryInput& in) const;
    double rateCommission(const GulfProjectRecoveryInput& in) const;
    double rateReserveForPeril(const GulfProjectRecoveryInput& in) const;
    double rateBrokerageForTerm(const GulfProjectRecoveryInput& in) const;
    double rateLoadingForPeril(const GulfProjectRecoveryInput& in) const;
    double rateLevyForTerm(const GulfProjectRecoveryInput& in) const;
    double rateBrokerageForPeril(const GulfProjectRecoveryInput& in) const;
    double rateCommissionByRoute(const GulfProjectRecoveryInput& in) const;
    std::vector<std::string> validate(const GulfProjectRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
