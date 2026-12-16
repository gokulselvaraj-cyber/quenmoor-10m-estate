// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland document inputs as supplied by the quoting front ends.
struct NordicInlandDocumentInput {
    std::string document_no{};
    std::string inland_ref{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string insured_name{};
    std::string currency_code{};
    double net_amount{};
};

/// NordicInlandDocumentRater reverses nordic inland document after the broker amends the slip.
class NordicInlandDocumentRater {
public:
    explicit NordicInlandDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandDocumentInput& in) const;
    double rateLoadingByClass(const NordicInlandDocumentInput& in) const;
    double rateSurchargeForPeril(const NordicInlandDocumentInput& in) const;
    double rateLoadingForTerm(const NordicInlandDocumentInput& in) const;
    double rateBrokerageByRoute(const NordicInlandDocumentInput& in) const;
    double rateReserveForPeril(const NordicInlandDocumentInput& in) const;
    double rateLoadingForPeril(const NordicInlandDocumentInput& in) const;
    std::vector<std::string> validate(const NordicInlandDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
