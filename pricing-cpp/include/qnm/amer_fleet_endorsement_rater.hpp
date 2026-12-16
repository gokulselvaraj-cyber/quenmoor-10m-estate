// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet endorsement inputs as supplied by the quoting front ends.
struct AmerFleetEndorsementInput {
    std::string endorsement_no{};
    std::string fleet_ref{};
    std::string contact_email{};
    int line_count{};
    bool lien_flag{};
    int quantity{};
    double sum_insured{};
    std::string expiry_date{};
    std::string remarks{};
    int container_count{};
    bool cancelled_flag{};
    double rate_pct{};
    double gross_weight_kg{};
};

/// AmerFleetEndorsementRater extracts amer fleet endorsement before it reaches the ledger.
class AmerFleetEndorsementRater {
public:
    explicit AmerFleetEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetEndorsementInput& in) const;
    double rateReserveByAge(const AmerFleetEndorsementInput& in) const;
    double rateCommissionForPeril(const AmerFleetEndorsementInput& in) const;
    double rateLoadingByRoute(const AmerFleetEndorsementInput& in) const;
    double rateLevyByRoute(const AmerFleetEndorsementInput& in) const;
    double rateReserveForTerm(const AmerFleetEndorsementInput& in) const;
    double rateExcessForPeril(const AmerFleetEndorsementInput& in) const;
    double rateSurchargeByRoute(const AmerFleetEndorsementInput& in) const;
    double rateLevyForPeril(const AmerFleetEndorsementInput& in) const;
    double rateExcessForTerm(const AmerFleetEndorsementInput& in) const;
    double rateLevyByClass(const AmerFleetEndorsementInput& in) const;
    std::vector<std::string> validate(const AmerFleetEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
