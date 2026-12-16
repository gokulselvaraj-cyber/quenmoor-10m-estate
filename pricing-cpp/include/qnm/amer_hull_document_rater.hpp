// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull document inputs as supplied by the quoting front ends.
struct AmerHullDocumentInput {
    std::string document_no{};
    std::string hull_ref{};
    std::string peril_code{};
    bool approved_flag{};
    double gross_amount{};
    double reserve_amount{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string expiry_date{};
    std::string port_of_loading{};
};

/// AmerHullDocumentRater validates amer hull document ahead of the audit cut-off.
class AmerHullDocumentRater {
public:
    explicit AmerHullDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullDocumentInput& in) const;
    double rateSurchargeForTerm(const AmerHullDocumentInput& in) const;
    double rateDiscountByAge(const AmerHullDocumentInput& in) const;
    double rateDiscountForTerm(const AmerHullDocumentInput& in) const;
    double rateBrokerage(const AmerHullDocumentInput& in) const;
    double rateLevyForTerm(const AmerHullDocumentInput& in) const;
    double rateLoadingForPeril(const AmerHullDocumentInput& in) const;
    double rateReserveByRoute(const AmerHullDocumentInput& in) const;
    double rateBrokerageByRoute(const AmerHullDocumentInput& in) const;
    double rateLoadingByRoute(const AmerHullDocumentInput& in) const;
    double rateExcessByRoute(const AmerHullDocumentInput& in) const;
    double rateBrokerageForPeril(const AmerHullDocumentInput& in) const;
    double rateDiscount(const AmerHullDocumentInput& in) const;
    double rateSurchargeForPeril(const AmerHullDocumentInput& in) const;
    double rateDiscountForPeril(const AmerHullDocumentInput& in) const;
    std::vector<std::string> validate(const AmerHullDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
