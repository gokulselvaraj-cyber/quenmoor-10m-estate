// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland document inputs as supplied by the quoting front ends.
struct AmerInlandDocumentInput {
    std::string document_no{};
    std::string inland_ref{};
    std::string contact_email{};
    std::string peril_code{};
    std::string currency_code{};
    int quantity{};
    int line_count{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string created_by{};
    double reserve_amount{};
};

/// AmerInlandDocumentRater reports on amer inland document for the claims handler queue.
class AmerInlandDocumentRater {
public:
    explicit AmerInlandDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandDocumentInput& in) const;
    double rateSurchargeByAge(const AmerInlandDocumentInput& in) const;
    double rateSurchargeForTerm(const AmerInlandDocumentInput& in) const;
    double rateReserveByAge(const AmerInlandDocumentInput& in) const;
    double rateLoadingByAge(const AmerInlandDocumentInput& in) const;
    double rateLoadingForPeril(const AmerInlandDocumentInput& in) const;
    double rateCommissionByClass(const AmerInlandDocumentInput& in) const;
    std::vector<std::string> validate(const AmerInlandDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
