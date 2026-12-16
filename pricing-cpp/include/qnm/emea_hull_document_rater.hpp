// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull document inputs as supplied by the quoting front ends.
struct EmeaHullDocumentInput {
    std::string document_no{};
    std::string hull_ref{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string remarks{};
    double deductible_amount{};
    std::string effective_date{};
    double gross_weight_kg{};
    int priority{};
    std::string created_ts{};
    double tax_amount{};
    int quantity{};
};

/// EmeaHullDocumentRater extracts emea hull document when the vessel changes flag.
class EmeaHullDocumentRater {
public:
    explicit EmeaHullDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullDocumentInput& in) const;
    double rateBrokerageByRoute(const EmeaHullDocumentInput& in) const;
    double rateSurchargeByRoute(const EmeaHullDocumentInput& in) const;
    double rateLevyByAge(const EmeaHullDocumentInput& in) const;
    double rateCommissionForTerm(const EmeaHullDocumentInput& in) const;
    double rateLevyForPeril(const EmeaHullDocumentInput& in) const;
    std::vector<std::string> validate(const EmeaHullDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
