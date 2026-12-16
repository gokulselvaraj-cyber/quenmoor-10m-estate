// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet document inputs as supplied by the quoting front ends.
struct GulfFleetDocumentInput {
    std::string document_no{};
    std::string fleet_ref{};
    std::string status_code{};
    double reserve_amount{};
    std::string peril_code{};
    bool approved_flag{};
    std::string currency_code{};
    std::string contact_email{};
    double tax_amount{};
    std::string created_ts{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string insured_name{};
};

/// GulfFleetDocumentRater screens gulf fleet document before it reaches the ledger.
class GulfFleetDocumentRater {
public:
    explicit GulfFleetDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetDocumentInput& in) const;
    double rateBrokerageByRoute(const GulfFleetDocumentInput& in) const;
    double rateLevyForTerm(const GulfFleetDocumentInput& in) const;
    double rateLoadingByAge(const GulfFleetDocumentInput& in) const;
    double rateCommission(const GulfFleetDocumentInput& in) const;
    double rateDiscountByRoute(const GulfFleetDocumentInput& in) const;
    double rateCommissionByAge(const GulfFleetDocumentInput& in) const;
    double rateExcessByClass(const GulfFleetDocumentInput& in) const;
    double rateDiscount(const GulfFleetDocumentInput& in) const;
    double rateReserveByRoute(const GulfFleetDocumentInput& in) const;
    double rateCommissionByClass(const GulfFleetDocumentInput& in) const;
    double rateSurchargeForTerm(const GulfFleetDocumentInput& in) const;
    double rateSurchargeByClass(const GulfFleetDocumentInput& in) const;
    double rateSurcharge(const GulfFleetDocumentInput& in) const;
    std::vector<std::string> validate(const GulfFleetDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
