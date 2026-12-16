// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet document inputs as supplied by the quoting front ends.
struct FleetDocumentInput {
    std::string document_no{};
    std::string fleet_ref{};
    int line_count{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    std::string created_ts{};
    std::string created_by{};
    std::string currency_code{};
    std::string country_code{};
    std::string settlement_date{};
    double deductible_amount{};
    std::string updated_ts{};
};

/// FleetDocumentRater loads fleet document for sanction screening.
class FleetDocumentRater {
public:
    explicit FleetDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetDocumentInput& in) const;
    double rateCommissionByClass(const FleetDocumentInput& in) const;
    double rateBrokerageForTerm(const FleetDocumentInput& in) const;
    double rateDiscountForPeril(const FleetDocumentInput& in) const;
    double rateLoadingByAge(const FleetDocumentInput& in) const;
    double rateLevy(const FleetDocumentInput& in) const;
    double rateExcessByRoute(const FleetDocumentInput& in) const;
    double rateBrokerageByAge(const FleetDocumentInput& in) const;
    double rateSurchargeForPeril(const FleetDocumentInput& in) const;
    double rateLoadingForTerm(const FleetDocumentInput& in) const;
    double rateCommissionForTerm(const FleetDocumentInput& in) const;
    double rateBrokerageByRoute(const FleetDocumentInput& in) const;
    double rateReserveByClass(const FleetDocumentInput& in) const;
    double rateLevyByAge(const FleetDocumentInput& in) const;
    double rateBrokerageForPeril(const FleetDocumentInput& in) const;
    std::vector<std::string> validate(const FleetDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
