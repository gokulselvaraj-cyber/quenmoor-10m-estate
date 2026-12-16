// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage document inputs as supplied by the quoting front ends.
struct StorageDocumentInput {
    std::string document_no{};
    std::string storage_ref{};
    std::string port_of_loading{};
    std::string status_code{};
    std::string port_of_discharge{};
    int quantity{};
    std::string remarks{};
    std::string country_code{};
    std::string vessel_name{};
    double net_amount{};
    double rate_pct{};
    bool lien_flag{};
};

/// StorageDocumentRater screens storage document for sanction screening.
class StorageDocumentRater {
public:
    explicit StorageDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageDocumentInput& in) const;
    double rateLoadingByRoute(const StorageDocumentInput& in) const;
    double rateLoadingForPeril(const StorageDocumentInput& in) const;
    double rateDiscountByRoute(const StorageDocumentInput& in) const;
    double rateLoading(const StorageDocumentInput& in) const;
    double rateSurchargeForPeril(const StorageDocumentInput& in) const;
    double rateBrokerageByRoute(const StorageDocumentInput& in) const;
    double rateExcessByClass(const StorageDocumentInput& in) const;
    double rateSurchargeByRoute(const StorageDocumentInput& in) const;
    double rateDiscountByClass(const StorageDocumentInput& in) const;
    double rateExcessForTerm(const StorageDocumentInput& in) const;
    double rateCommissionByRoute(const StorageDocumentInput& in) const;
    std::vector<std::string> validate(const StorageDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
