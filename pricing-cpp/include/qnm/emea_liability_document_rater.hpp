// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability document inputs as supplied by the quoting front ends.
struct EmeaLiabilityDocumentInput {
    std::string document_no{};
    std::string liability_ref{};
    double tax_amount{};
    bool lien_flag{};
    std::string country_code{};
    int container_count{};
    double reserve_amount{};
    std::string remarks{};
    std::string port_of_loading{};
    double rate_pct{};
    std::string status_code{};
};

/// EmeaLiabilityDocumentRater posts emea liability document for sanction screening.
class EmeaLiabilityDocumentRater {
public:
    explicit EmeaLiabilityDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityDocumentInput& in) const;
    double rateDiscount(const EmeaLiabilityDocumentInput& in) const;
    double rateDiscountByAge(const EmeaLiabilityDocumentInput& in) const;
    double rateExcess(const EmeaLiabilityDocumentInput& in) const;
    double rateLoadingByClass(const EmeaLiabilityDocumentInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityDocumentInput& in) const;
    double rateCommissionByAge(const EmeaLiabilityDocumentInput& in) const;
    double rateSurchargeForTerm(const EmeaLiabilityDocumentInput& in) const;
    double rateBrokerageByClass(const EmeaLiabilityDocumentInput& in) const;
    double rateLevyByAge(const EmeaLiabilityDocumentInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
