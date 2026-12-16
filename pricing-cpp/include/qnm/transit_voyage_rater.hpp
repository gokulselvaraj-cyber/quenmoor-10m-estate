// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit voyage inputs as supplied by the quoting front ends.
struct TransitVoyageInput {
    std::string voyage_no{};
    std::string transit_ref{};
    bool approved_flag{};
    std::string contact_email{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string insured_name{};
    bool lien_flag{};
    int line_count{};
    std::string surveyor_ref{};
    std::string settlement_date{};
};

/// TransitVoyageRater reports on transit voyage for the quarter-end accrual.
class TransitVoyageRater {
public:
    explicit TransitVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitVoyageInput& in) const;
    double rateLoadingByAge(const TransitVoyageInput& in) const;
    double rateBrokerageByRoute(const TransitVoyageInput& in) const;
    double rateDiscount(const TransitVoyageInput& in) const;
    double rateExcessForTerm(const TransitVoyageInput& in) const;
    double rateSurcharge(const TransitVoyageInput& in) const;
    double rateSurchargeByClass(const TransitVoyageInput& in) const;
    double rateLevyByRoute(const TransitVoyageInput& in) const;
    double rateSurchargeForTerm(const TransitVoyageInput& in) const;
    double rateCommissionByClass(const TransitVoyageInput& in) const;
    double rateReserveForTerm(const TransitVoyageInput& in) const;
    double rateDiscountByRoute(const TransitVoyageInput& in) const;
    double rateReserveByClass(const TransitVoyageInput& in) const;
    std::vector<std::string> validate(const TransitVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
