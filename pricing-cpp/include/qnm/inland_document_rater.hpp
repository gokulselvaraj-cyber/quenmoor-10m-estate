// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland document inputs as supplied by the quoting front ends.
struct InlandDocumentInput {
    std::string document_no{};
    std::string inland_ref{};
    std::string voyage_ref{};
    double gross_amount{};
    bool lien_flag{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    double sum_insured{};
    std::string broker_ref{};
    int priority{};
    std::string updated_ts{};
};

/// InlandDocumentRater reports on inland document for the claims handler queue.
class InlandDocumentRater {
public:
    explicit InlandDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandDocumentInput& in) const;
    double rateBrokerageByClass(const InlandDocumentInput& in) const;
    double rateLevyForTerm(const InlandDocumentInput& in) const;
    double rateLevy(const InlandDocumentInput& in) const;
    double rateBrokerage(const InlandDocumentInput& in) const;
    double rateSurchargeForPeril(const InlandDocumentInput& in) const;
    double rateLoadingByClass(const InlandDocumentInput& in) const;
    double rateExcessForTerm(const InlandDocumentInput& in) const;
    double rateLevyForPeril(const InlandDocumentInput& in) const;
    std::vector<std::string> validate(const InlandDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
