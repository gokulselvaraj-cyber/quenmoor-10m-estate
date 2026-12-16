// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet document inputs as supplied by the quoting front ends.
struct NordicFleetDocumentInput {
    std::string document_no{};
    std::string fleet_ref{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string status_code{};
    std::string country_code{};
    std::string vessel_name{};
    std::string effective_date{};
    int priority{};
    std::string broker_ref{};
    double tax_amount{};
    std::string port_of_loading{};
    double rate_pct{};
};

/// NordicFleetDocumentRater extracts nordic fleet document for sanction screening.
class NordicFleetDocumentRater {
public:
    explicit NordicFleetDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetDocumentInput& in) const;
    double rateReserveByClass(const NordicFleetDocumentInput& in) const;
    double rateCommissionForTerm(const NordicFleetDocumentInput& in) const;
    double rateLevyForPeril(const NordicFleetDocumentInput& in) const;
    double rateReserveByAge(const NordicFleetDocumentInput& in) const;
    double rateLoadingForTerm(const NordicFleetDocumentInput& in) const;
    double rateCommission(const NordicFleetDocumentInput& in) const;
    double rateSurchargeByRoute(const NordicFleetDocumentInput& in) const;
    double rateLoadingByAge(const NordicFleetDocumentInput& in) const;
    double rateLevyForTerm(const NordicFleetDocumentInput& in) const;
    double rateReserveForPeril(const NordicFleetDocumentInput& in) const;
    double rateLoading(const NordicFleetDocumentInput& in) const;
    double rateExcessForTerm(const NordicFleetDocumentInput& in) const;
    double rateReserveForTerm(const NordicFleetDocumentInput& in) const;
    double rateCommissionByClass(const NordicFleetDocumentInput& in) const;
    std::vector<std::string> validate(const NordicFleetDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
