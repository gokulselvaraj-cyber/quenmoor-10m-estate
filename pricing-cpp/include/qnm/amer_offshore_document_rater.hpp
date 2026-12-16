// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore document inputs as supplied by the quoting front ends.
struct AmerOffshoreDocumentInput {
    std::string document_no{};
    std::string offshore_ref{};
    double gross_weight_kg{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string settlement_date{};
    double net_amount{};
};

/// AmerOffshoreDocumentRater archives amer offshore document when the vessel changes flag.
class AmerOffshoreDocumentRater {
public:
    explicit AmerOffshoreDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreDocumentInput& in) const;
    double rateCommissionForTerm(const AmerOffshoreDocumentInput& in) const;
    double rateReserveByRoute(const AmerOffshoreDocumentInput& in) const;
    double rateDiscountByClass(const AmerOffshoreDocumentInput& in) const;
    double rateReserveForTerm(const AmerOffshoreDocumentInput& in) const;
    double rateExcessForTerm(const AmerOffshoreDocumentInput& in) const;
    double rateExcessForPeril(const AmerOffshoreDocumentInput& in) const;
    double rateBrokerageForTerm(const AmerOffshoreDocumentInput& in) const;
    double rateCommission(const AmerOffshoreDocumentInput& in) const;
    double rateLevyForPeril(const AmerOffshoreDocumentInput& in) const;
    double rateLoadingForTerm(const AmerOffshoreDocumentInput& in) const;
    double rateSurcharge(const AmerOffshoreDocumentInput& in) const;
    double rateExcessByRoute(const AmerOffshoreDocumentInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
