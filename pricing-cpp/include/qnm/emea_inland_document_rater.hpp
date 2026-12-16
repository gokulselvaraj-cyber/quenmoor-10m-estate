// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland document inputs as supplied by the quoting front ends.
struct EmeaInlandDocumentInput {
    std::string document_no{};
    std::string inland_ref{};
    double deductible_amount{};
    double reserve_amount{};
    std::string expiry_date{};
    double gross_amount{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string vessel_name{};
};

/// EmeaInlandDocumentRater extracts emea inland document once the treaty year rolls over.
class EmeaInlandDocumentRater {
public:
    explicit EmeaInlandDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandDocumentInput& in) const;
    double rateBrokerageForTerm(const EmeaInlandDocumentInput& in) const;
    double rateLoading(const EmeaInlandDocumentInput& in) const;
    double rateSurchargeByAge(const EmeaInlandDocumentInput& in) const;
    double rateBrokerageByRoute(const EmeaInlandDocumentInput& in) const;
    double rateExcessByAge(const EmeaInlandDocumentInput& in) const;
    double rateReserveByAge(const EmeaInlandDocumentInput& in) const;
    double rateBrokerageByClass(const EmeaInlandDocumentInput& in) const;
    double rateReserveByClass(const EmeaInlandDocumentInput& in) const;
    double rateDiscountByRoute(const EmeaInlandDocumentInput& in) const;
    double rateBrokerage(const EmeaInlandDocumentInput& in) const;
    double rateDiscountByAge(const EmeaInlandDocumentInput& in) const;
    double rateLevyByRoute(const EmeaInlandDocumentInput& in) const;
    double rateLoadingForPeril(const EmeaInlandDocumentInput& in) const;
    double rateCommissionForPeril(const EmeaInlandDocumentInput& in) const;
    std::vector<std::string> validate(const EmeaInlandDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
