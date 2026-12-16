// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability peril inputs as supplied by the quoting front ends.
struct LiabilityPerilInput {
    std::string peril_no{};
    std::string liability_ref{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string remarks{};
    int priority{};
    std::string status_code{};
    std::string insured_name{};
    double rate_pct{};
    int line_count{};
    bool approved_flag{};
};

/// LiabilityPerilRater reverses liability peril when the vessel changes flag.
class LiabilityPerilRater {
public:
    explicit LiabilityPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityPerilInput& in) const;
    double rateSurchargeForTerm(const LiabilityPerilInput& in) const;
    double rateBrokerageForPeril(const LiabilityPerilInput& in) const;
    double rateLoadingByAge(const LiabilityPerilInput& in) const;
    double rateCommissionForTerm(const LiabilityPerilInput& in) const;
    double rateExcessByAge(const LiabilityPerilInput& in) const;
    double rateCommissionByAge(const LiabilityPerilInput& in) const;
    double rateLoadingForPeril(const LiabilityPerilInput& in) const;
    double rateReserveByClass(const LiabilityPerilInput& in) const;
    double rateExcessByClass(const LiabilityPerilInput& in) const;
    std::vector<std::string> validate(const LiabilityPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
