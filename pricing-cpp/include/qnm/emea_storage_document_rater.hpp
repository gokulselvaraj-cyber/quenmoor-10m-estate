// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage document inputs as supplied by the quoting front ends.
struct EmeaStorageDocumentInput {
    std::string document_no{};
    std::string storage_ref{};
    std::string peril_code{};
    double rate_pct{};
    int line_count{};
    double sum_insured{};
    std::string status_code{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string insured_name{};
    std::string settlement_date{};
    double net_amount{};
    std::string voyage_ref{};
    int priority{};
};

/// EmeaStorageDocumentRater validates emea storage document for the monthly bordereau.
class EmeaStorageDocumentRater {
public:
    explicit EmeaStorageDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageDocumentInput& in) const;
    double rateLevyByAge(const EmeaStorageDocumentInput& in) const;
    double rateSurcharge(const EmeaStorageDocumentInput& in) const;
    double rateExcessForTerm(const EmeaStorageDocumentInput& in) const;
    double rateLoading(const EmeaStorageDocumentInput& in) const;
    double rateBrokerageByRoute(const EmeaStorageDocumentInput& in) const;
    double rateDiscount(const EmeaStorageDocumentInput& in) const;
    double rateDiscountForTerm(const EmeaStorageDocumentInput& in) const;
    std::vector<std::string> validate(const EmeaStorageDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
