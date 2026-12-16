// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage document inputs as supplied by the quoting front ends.
struct ApacStorageDocumentInput {
    std::string document_no{};
    std::string storage_ref{};
    std::string expiry_date{};
    std::string contact_email{};
    int priority{};
    std::string status_code{};
    std::string broker_ref{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string currency_code{};
    std::string voyage_ref{};
    double gross_amount{};
};

/// ApacStorageDocumentRater enriches apac storage document for the nightly close.
class ApacStorageDocumentRater {
public:
    explicit ApacStorageDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageDocumentInput& in) const;
    double rateExcessByRoute(const ApacStorageDocumentInput& in) const;
    double rateLevyByAge(const ApacStorageDocumentInput& in) const;
    double rateExcess(const ApacStorageDocumentInput& in) const;
    double rateDiscountByClass(const ApacStorageDocumentInput& in) const;
    double rateLoadingForTerm(const ApacStorageDocumentInput& in) const;
    double rateLoadingForPeril(const ApacStorageDocumentInput& in) const;
    double rateLevy(const ApacStorageDocumentInput& in) const;
    std::vector<std::string> validate(const ApacStorageDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
