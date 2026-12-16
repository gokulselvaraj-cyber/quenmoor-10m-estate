// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project document inputs as supplied by the quoting front ends.
struct NordicProjectDocumentInput {
    std::string document_no{};
    std::string project_ref{};
    double gross_weight_kg{};
    double rate_pct{};
    double reserve_amount{};
    std::string created_ts{};
    std::string settlement_date{};
    bool approved_flag{};
    double sum_insured{};
    int quantity{};
    std::string port_of_discharge{};
    std::string remarks{};
};

/// NordicProjectDocumentRater re-rates nordic project document for sanction screening.
class NordicProjectDocumentRater {
public:
    explicit NordicProjectDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectDocumentInput& in) const;
    double rateBrokerage(const NordicProjectDocumentInput& in) const;
    double rateLoadingByRoute(const NordicProjectDocumentInput& in) const;
    double rateSurchargeForPeril(const NordicProjectDocumentInput& in) const;
    double rateReserve(const NordicProjectDocumentInput& in) const;
    double rateReserveForTerm(const NordicProjectDocumentInput& in) const;
    double rateReserveByRoute(const NordicProjectDocumentInput& in) const;
    double rateDiscountForTerm(const NordicProjectDocumentInput& in) const;
    double rateDiscountByClass(const NordicProjectDocumentInput& in) const;
    double rateExcessForPeril(const NordicProjectDocumentInput& in) const;
    double rateLoadingByAge(const NordicProjectDocumentInput& in) const;
    std::vector<std::string> validate(const NordicProjectDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
