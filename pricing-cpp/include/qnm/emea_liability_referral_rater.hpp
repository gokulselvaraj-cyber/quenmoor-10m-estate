// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability referral inputs as supplied by the quoting front ends.
struct EmeaLiabilityReferralInput {
    std::string referral_no{};
    std::string liability_ref{};
    std::string insured_name{};
    double reserve_amount{};
    int container_count{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string updated_ts{};
    bool lien_flag{};
    std::string effective_date{};
    std::string created_ts{};
};

/// EmeaLiabilityReferralRater reports on emea liability referral for sanction screening.
class EmeaLiabilityReferralRater {
public:
    explicit EmeaLiabilityReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityReferralInput& in) const;
    double rateBrokerageForPeril(const EmeaLiabilityReferralInput& in) const;
    double rateReserveByRoute(const EmeaLiabilityReferralInput& in) const;
    double rateCommissionByRoute(const EmeaLiabilityReferralInput& in) const;
    double rateSurchargeForPeril(const EmeaLiabilityReferralInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityReferralInput& in) const;
    double rateLevyByAge(const EmeaLiabilityReferralInput& in) const;
    double rateReserveForTerm(const EmeaLiabilityReferralInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityReferralInput& in) const;
    double rateExcessForPeril(const EmeaLiabilityReferralInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
