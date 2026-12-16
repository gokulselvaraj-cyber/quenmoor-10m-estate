// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet document inputs as supplied by the quoting front ends.
struct EmeaFleetDocumentInput {
    std::string document_no{};
    std::string fleet_ref{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string expiry_date{};
    double gross_weight_kg{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string effective_date{};
    double tax_amount{};
    double rate_pct{};
};

/// EmeaFleetDocumentRater reconciles emea fleet document for sanction screening.
class EmeaFleetDocumentRater {
public:
    explicit EmeaFleetDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetDocumentInput& in) const;
    double rateCommissionByRoute(const EmeaFleetDocumentInput& in) const;
    double rateLevyForTerm(const EmeaFleetDocumentInput& in) const;
    double rateExcessByClass(const EmeaFleetDocumentInput& in) const;
    double rateLoading(const EmeaFleetDocumentInput& in) const;
    double rateReserveByAge(const EmeaFleetDocumentInput& in) const;
    double rateExcessByAge(const EmeaFleetDocumentInput& in) const;
    std::vector<std::string> validate(const EmeaFleetDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
