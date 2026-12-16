// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage document inputs as supplied by the quoting front ends.
struct NordicStorageDocumentInput {
    std::string document_no{};
    std::string storage_ref{};
    std::string surveyor_ref{};
    std::string created_ts{};
    bool lien_flag{};
    std::string country_code{};
    std::string status_code{};
    double sum_insured{};
    int priority{};
    std::string currency_code{};
};

/// NordicStorageDocumentRater extracts nordic storage document for sanction screening.
class NordicStorageDocumentRater {
public:
    explicit NordicStorageDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageDocumentInput& in) const;
    double rateLevyForTerm(const NordicStorageDocumentInput& in) const;
    double rateSurchargeByClass(const NordicStorageDocumentInput& in) const;
    double rateBrokerage(const NordicStorageDocumentInput& in) const;
    double rateExcess(const NordicStorageDocumentInput& in) const;
    double rateSurchargeForTerm(const NordicStorageDocumentInput& in) const;
    double rateExcessByRoute(const NordicStorageDocumentInput& in) const;
    double rateBrokerageByRoute(const NordicStorageDocumentInput& in) const;
    double rateReserve(const NordicStorageDocumentInput& in) const;
    double rateLevyByRoute(const NordicStorageDocumentInput& in) const;
    std::vector<std::string> validate(const NordicStorageDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
