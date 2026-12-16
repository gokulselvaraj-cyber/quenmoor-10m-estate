// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage document inputs as supplied by the quoting front ends.
struct IberiaStorageDocumentInput {
    std::string document_no{};
    std::string storage_ref{};
    int line_count{};
    double gross_amount{};
    std::string surveyor_ref{};
    double reserve_amount{};
    double sum_insured{};
    std::string port_of_discharge{};
    int priority{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string broker_ref{};
    std::string expiry_date{};
};

/// IberiaStorageDocumentRater reverses iberia storage document for the claims handler queue.
class IberiaStorageDocumentRater {
public:
    explicit IberiaStorageDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageDocumentInput& in) const;
    double rateLoading(const IberiaStorageDocumentInput& in) const;
    double rateLevyByClass(const IberiaStorageDocumentInput& in) const;
    double rateReserveByClass(const IberiaStorageDocumentInput& in) const;
    double rateLoadingForPeril(const IberiaStorageDocumentInput& in) const;
    std::vector<std::string> validate(const IberiaStorageDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
