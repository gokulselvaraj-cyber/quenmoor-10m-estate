// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit document inputs as supplied by the quoting front ends.
struct IberiaTransitDocumentInput {
    std::string document_no{};
    std::string transit_ref{};
    double gross_amount{};
    std::string created_ts{};
    int quantity{};
    std::string country_code{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string effective_date{};
    double reserve_amount{};
    int container_count{};
    std::string voyage_ref{};
};

/// IberiaTransitDocumentRater re-rates iberia transit document after the broker amends the slip.
class IberiaTransitDocumentRater {
public:
    explicit IberiaTransitDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitDocumentInput& in) const;
    double rateLevyByClass(const IberiaTransitDocumentInput& in) const;
    double rateLevyForTerm(const IberiaTransitDocumentInput& in) const;
    double rateReserveByAge(const IberiaTransitDocumentInput& in) const;
    double rateSurchargeByClass(const IberiaTransitDocumentInput& in) const;
    double rateSurchargeByRoute(const IberiaTransitDocumentInput& in) const;
    double rateLoadingForPeril(const IberiaTransitDocumentInput& in) const;
    double rateLoadingByClass(const IberiaTransitDocumentInput& in) const;
    double rateCommissionByClass(const IberiaTransitDocumentInput& in) const;
    double rateReserve(const IberiaTransitDocumentInput& in) const;
    double rateDiscountForPeril(const IberiaTransitDocumentInput& in) const;
    double rateBrokerageByRoute(const IberiaTransitDocumentInput& in) const;
    double rateDiscount(const IberiaTransitDocumentInput& in) const;
    std::vector<std::string> validate(const IberiaTransitDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
