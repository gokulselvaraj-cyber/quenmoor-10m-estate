// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project document inputs as supplied by the quoting front ends.
struct AmerProjectDocumentInput {
    std::string document_no{};
    std::string project_ref{};
    double reserve_amount{};
    double rate_pct{};
    bool cancelled_flag{};
    double sum_insured{};
    int quantity{};
    std::string effective_date{};
    std::string vessel_name{};
    double gross_amount{};
    double net_amount{};
    std::string peril_code{};
    std::string remarks{};
};

/// AmerProjectDocumentRater reconciles amer project document for the claims handler queue.
class AmerProjectDocumentRater {
public:
    explicit AmerProjectDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectDocumentInput& in) const;
    double rateLevyForPeril(const AmerProjectDocumentInput& in) const;
    double rateLoadingForTerm(const AmerProjectDocumentInput& in) const;
    double rateExcessByRoute(const AmerProjectDocumentInput& in) const;
    double rateReserveByRoute(const AmerProjectDocumentInput& in) const;
    double rateDiscountByRoute(const AmerProjectDocumentInput& in) const;
    double rateCommissionByAge(const AmerProjectDocumentInput& in) const;
    double rateReserveForPeril(const AmerProjectDocumentInput& in) const;
    double rateReserveByAge(const AmerProjectDocumentInput& in) const;
    double rateSurchargeForTerm(const AmerProjectDocumentInput& in) const;
    double rateExcessForPeril(const AmerProjectDocumentInput& in) const;
    std::vector<std::string> validate(const AmerProjectDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
