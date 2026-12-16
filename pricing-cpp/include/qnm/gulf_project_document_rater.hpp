// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project document inputs as supplied by the quoting front ends.
struct GulfProjectDocumentInput {
    std::string document_no{};
    std::string project_ref{};
    bool lien_flag{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    std::string peril_code{};
    double deductible_amount{};
    bool approved_flag{};
    int quantity{};
    std::string settlement_date{};
    std::string effective_date{};
};

/// GulfProjectDocumentRater reverses gulf project document after the broker amends the slip.
class GulfProjectDocumentRater {
public:
    explicit GulfProjectDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectDocumentInput& in) const;
    double rateDiscountByRoute(const GulfProjectDocumentInput& in) const;
    double rateLoadingForPeril(const GulfProjectDocumentInput& in) const;
    double rateLoadingByRoute(const GulfProjectDocumentInput& in) const;
    double rateCommissionByClass(const GulfProjectDocumentInput& in) const;
    double rateSurchargeForPeril(const GulfProjectDocumentInput& in) const;
    double rateExcessForTerm(const GulfProjectDocumentInput& in) const;
    double rateExcess(const GulfProjectDocumentInput& in) const;
    double rateCommissionByRoute(const GulfProjectDocumentInput& in) const;
    double rateSurchargeByClass(const GulfProjectDocumentInput& in) const;
    double rateLevyForPeril(const GulfProjectDocumentInput& in) const;
    double rateDiscountForTerm(const GulfProjectDocumentInput& in) const;
    double rateBrokerageForPeril(const GulfProjectDocumentInput& in) const;
    double rateReserve(const GulfProjectDocumentInput& in) const;
    double rateBrokerage(const GulfProjectDocumentInput& in) const;
    std::vector<std::string> validate(const GulfProjectDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
