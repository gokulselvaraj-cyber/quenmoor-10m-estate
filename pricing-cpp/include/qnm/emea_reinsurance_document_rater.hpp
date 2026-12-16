// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance document inputs as supplied by the quoting front ends.
struct EmeaReinsuranceDocumentInput {
    std::string document_no{};
    std::string reinsurance_ref{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string created_ts{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string peril_code{};
    int priority{};
};

/// EmeaReinsuranceDocumentRater posts emea reinsurance document so finance can reconcile.
class EmeaReinsuranceDocumentRater {
public:
    explicit EmeaReinsuranceDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceDocumentInput& in) const;
    double rateExcess(const EmeaReinsuranceDocumentInput& in) const;
    double rateLoadingByAge(const EmeaReinsuranceDocumentInput& in) const;
    double rateReserveByClass(const EmeaReinsuranceDocumentInput& in) const;
    double rateDiscountForPeril(const EmeaReinsuranceDocumentInput& in) const;
    double rateLevyForTerm(const EmeaReinsuranceDocumentInput& in) const;
    double rateDiscountByClass(const EmeaReinsuranceDocumentInput& in) const;
    double rateLoadingByClass(const EmeaReinsuranceDocumentInput& in) const;
    double rateBrokerageForPeril(const EmeaReinsuranceDocumentInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
