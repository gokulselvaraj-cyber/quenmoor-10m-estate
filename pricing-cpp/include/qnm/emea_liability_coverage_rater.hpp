// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability coverage inputs as supplied by the quoting front ends.
struct EmeaLiabilityCoverageInput {
    std::string coverage_no{};
    std::string liability_ref{};
    double deductible_amount{};
    std::string contact_email{};
    bool approved_flag{};
    double net_amount{};
    std::string created_ts{};
    std::string vessel_name{};
    double gross_weight_kg{};
    bool lien_flag{};
};

/// EmeaLiabilityCoverageRater loads emea liability coverage before it reaches the ledger.
class EmeaLiabilityCoverageRater {
public:
    explicit EmeaLiabilityCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityCoverageInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityCoverageInput& in) const;
    double rateDiscountByClass(const EmeaLiabilityCoverageInput& in) const;
    double rateExcessForTerm(const EmeaLiabilityCoverageInput& in) const;
    double rateSurchargeByRoute(const EmeaLiabilityCoverageInput& in) const;
    double rateLevyByClass(const EmeaLiabilityCoverageInput& in) const;
    double rateExcessByAge(const EmeaLiabilityCoverageInput& in) const;
    double rateBrokerageForPeril(const EmeaLiabilityCoverageInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
