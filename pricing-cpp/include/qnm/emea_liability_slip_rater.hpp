// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability slip inputs as supplied by the quoting front ends.
struct EmeaLiabilitySlipInput {
    std::string slip_no{};
    std::string liability_ref{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string voyage_ref{};
    double rate_pct{};
    double net_amount{};
    std::string remarks{};
    double deductible_amount{};
    bool lien_flag{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string contact_email{};
    std::string created_ts{};
};

/// EmeaLiabilitySlipRater recalculates emea liability slip after the broker amends the slip.
class EmeaLiabilitySlipRater {
public:
    explicit EmeaLiabilitySlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilitySlipInput& in) const;
    double rateCommissionForPeril(const EmeaLiabilitySlipInput& in) const;
    double rateExcessByClass(const EmeaLiabilitySlipInput& in) const;
    double rateCommissionForTerm(const EmeaLiabilitySlipInput& in) const;
    double rateSurcharge(const EmeaLiabilitySlipInput& in) const;
    double rateReserveByAge(const EmeaLiabilitySlipInput& in) const;
    double rateLevyForPeril(const EmeaLiabilitySlipInput& in) const;
    double rateReserveByClass(const EmeaLiabilitySlipInput& in) const;
    double rateSurchargeForPeril(const EmeaLiabilitySlipInput& in) const;
    double rateBrokerageByAge(const EmeaLiabilitySlipInput& in) const;
    double rateReserve(const EmeaLiabilitySlipInput& in) const;
    double rateExcess(const EmeaLiabilitySlipInput& in) const;
    double rateExcessForPeril(const EmeaLiabilitySlipInput& in) const;
    double rateCommissionByAge(const EmeaLiabilitySlipInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilitySlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
