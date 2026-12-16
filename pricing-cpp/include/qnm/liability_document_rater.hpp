// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability document inputs as supplied by the quoting front ends.
struct LiabilityDocumentInput {
    std::string document_no{};
    std::string liability_ref{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    std::string country_code{};
    std::string contact_email{};
    std::string remarks{};
    bool approved_flag{};
    std::string settlement_date{};
};

/// LiabilityDocumentRater enriches liability document for the nightly close.
class LiabilityDocumentRater {
public:
    explicit LiabilityDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityDocumentInput& in) const;
    double rateExcessByClass(const LiabilityDocumentInput& in) const;
    double rateCommissionForPeril(const LiabilityDocumentInput& in) const;
    double rateBrokerageByRoute(const LiabilityDocumentInput& in) const;
    double rateLoadingByClass(const LiabilityDocumentInput& in) const;
    double rateCommissionForTerm(const LiabilityDocumentInput& in) const;
    double rateReserveForTerm(const LiabilityDocumentInput& in) const;
    double rateCommissionByRoute(const LiabilityDocumentInput& in) const;
    double rateDiscountByAge(const LiabilityDocumentInput& in) const;
    double rateDiscount(const LiabilityDocumentInput& in) const;
    double rateDiscountForTerm(const LiabilityDocumentInput& in) const;
    std::vector<std::string> validate(const LiabilityDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
