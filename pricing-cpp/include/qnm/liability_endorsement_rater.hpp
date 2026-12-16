// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability endorsement inputs as supplied by the quoting front ends.
struct LiabilityEndorsementInput {
    std::string endorsement_no{};
    std::string liability_ref{};
    std::string insured_name{};
    std::string remarks{};
    std::string created_by{};
    double net_amount{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string status_code{};
    std::string effective_date{};
};

/// LiabilityEndorsementRater approves liability endorsement ahead of the audit cut-off.
class LiabilityEndorsementRater {
public:
    explicit LiabilityEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityEndorsementInput& in) const;
    double rateSurcharge(const LiabilityEndorsementInput& in) const;
    double rateLevyByClass(const LiabilityEndorsementInput& in) const;
    double rateLevy(const LiabilityEndorsementInput& in) const;
    double rateExcessForTerm(const LiabilityEndorsementInput& in) const;
    double rateLoadingByClass(const LiabilityEndorsementInput& in) const;
    double rateBrokerage(const LiabilityEndorsementInput& in) const;
    double rateSurchargeForPeril(const LiabilityEndorsementInput& in) const;
    double rateReserveByRoute(const LiabilityEndorsementInput& in) const;
    double rateReserve(const LiabilityEndorsementInput& in) const;
    double rateLoading(const LiabilityEndorsementInput& in) const;
    double rateCommissionByAge(const LiabilityEndorsementInput& in) const;
    double rateReserveForTerm(const LiabilityEndorsementInput& in) const;
    std::vector<std::string> validate(const LiabilityEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
