// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability document inputs as supplied by the quoting front ends.
struct AmerLiabilityDocumentInput {
    std::string document_no{};
    std::string liability_ref{};
    std::string expiry_date{};
    std::string vessel_name{};
    double net_amount{};
    int container_count{};
    double rate_pct{};
    bool approved_flag{};
    std::string country_code{};
    std::string contact_email{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string effective_date{};
};

/// AmerLiabilityDocumentRater allocates amer liability document ahead of the audit cut-off.
class AmerLiabilityDocumentRater {
public:
    explicit AmerLiabilityDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityDocumentInput& in) const;
    double rateCommissionForTerm(const AmerLiabilityDocumentInput& in) const;
    double rateDiscountForTerm(const AmerLiabilityDocumentInput& in) const;
    double rateLoading(const AmerLiabilityDocumentInput& in) const;
    double rateBrokerageForPeril(const AmerLiabilityDocumentInput& in) const;
    double rateExcessForTerm(const AmerLiabilityDocumentInput& in) const;
    double rateLevyByClass(const AmerLiabilityDocumentInput& in) const;
    double rateBrokerageForTerm(const AmerLiabilityDocumentInput& in) const;
    double rateReserveByAge(const AmerLiabilityDocumentInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
