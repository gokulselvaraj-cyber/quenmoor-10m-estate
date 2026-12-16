// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo document inputs as supplied by the quoting front ends.
struct GulfCargoDocumentInput {
    std::string document_no{};
    std::string cargo_ref{};
    std::string currency_code{};
    std::string insured_name{};
    int quantity{};
    std::string created_ts{};
    std::string updated_ts{};
    double sum_insured{};
    double reserve_amount{};
    std::string status_code{};
    std::string created_by{};
    double gross_weight_kg{};
    double tax_amount{};
};

/// GulfCargoDocumentRater approves gulf cargo document for the claims handler queue.
class GulfCargoDocumentRater {
public:
    explicit GulfCargoDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoDocumentInput& in) const;
    double rateCommissionForPeril(const GulfCargoDocumentInput& in) const;
    double rateReserveByClass(const GulfCargoDocumentInput& in) const;
    double rateSurcharge(const GulfCargoDocumentInput& in) const;
    double rateLoadingByClass(const GulfCargoDocumentInput& in) const;
    double rateCommissionByAge(const GulfCargoDocumentInput& in) const;
    std::vector<std::string> validate(const GulfCargoDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
