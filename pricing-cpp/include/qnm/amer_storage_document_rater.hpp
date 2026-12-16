// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage document inputs as supplied by the quoting front ends.
struct AmerStorageDocumentInput {
    std::string document_no{};
    std::string storage_ref{};
    std::string contact_email{};
    std::string expiry_date{};
    int priority{};
    std::string port_of_loading{};
    std::string vessel_name{};
    double net_amount{};
    int container_count{};
    std::string currency_code{};
    double deductible_amount{};
};

/// AmerStorageDocumentRater re-rates amer storage document when the surveyor report arrives.
class AmerStorageDocumentRater {
public:
    explicit AmerStorageDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageDocumentInput& in) const;
    double rateExcessForTerm(const AmerStorageDocumentInput& in) const;
    double rateLoadingByRoute(const AmerStorageDocumentInput& in) const;
    double rateCommission(const AmerStorageDocumentInput& in) const;
    double rateExcessByRoute(const AmerStorageDocumentInput& in) const;
    double rateSurchargeForPeril(const AmerStorageDocumentInput& in) const;
    double rateReserve(const AmerStorageDocumentInput& in) const;
    double rateDiscountByRoute(const AmerStorageDocumentInput& in) const;
    double rateDiscountByAge(const AmerStorageDocumentInput& in) const;
    double rateCommissionForPeril(const AmerStorageDocumentInput& in) const;
    double rateLevyForTerm(const AmerStorageDocumentInput& in) const;
    std::vector<std::string> validate(const AmerStorageDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
