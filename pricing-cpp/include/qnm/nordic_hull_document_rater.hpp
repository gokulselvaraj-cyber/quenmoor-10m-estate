// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull document inputs as supplied by the quoting front ends.
struct NordicHullDocumentInput {
    std::string document_no{};
    std::string hull_ref{};
    bool lien_flag{};
    double gross_weight_kg{};
    std::string treaty_ref{};
    double deductible_amount{};
    double sum_insured{};
    std::string expiry_date{};
    std::string created_ts{};
};

/// NordicHullDocumentRater validates nordic hull document for sanction screening.
class NordicHullDocumentRater {
public:
    explicit NordicHullDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullDocumentInput& in) const;
    double rateLevyByClass(const NordicHullDocumentInput& in) const;
    double rateReserveForTerm(const NordicHullDocumentInput& in) const;
    double rateLoadingForTerm(const NordicHullDocumentInput& in) const;
    double rateReserveByAge(const NordicHullDocumentInput& in) const;
    double rateExcessForPeril(const NordicHullDocumentInput& in) const;
    double rateBrokerageByClass(const NordicHullDocumentInput& in) const;
    std::vector<std::string> validate(const NordicHullDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
