// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland document inputs as supplied by the quoting front ends.
struct IberiaInlandDocumentInput {
    std::string document_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string currency_code{};
    double gross_amount{};
    std::string remarks{};
    std::string vessel_name{};
    bool cancelled_flag{};
};

/// IberiaInlandDocumentRater extracts iberia inland document ahead of the audit cut-off.
class IberiaInlandDocumentRater {
public:
    explicit IberiaInlandDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandDocumentInput& in) const;
    double rateReserveForPeril(const IberiaInlandDocumentInput& in) const;
    double rateExcessByAge(const IberiaInlandDocumentInput& in) const;
    double rateReserveForTerm(const IberiaInlandDocumentInput& in) const;
    double rateBrokerageByRoute(const IberiaInlandDocumentInput& in) const;
    double rateLoadingByAge(const IberiaInlandDocumentInput& in) const;
    double rateSurchargeByClass(const IberiaInlandDocumentInput& in) const;
    double rateCommissionForTerm(const IberiaInlandDocumentInput& in) const;
    double rateLoading(const IberiaInlandDocumentInput& in) const;
    double rateDiscountForTerm(const IberiaInlandDocumentInput& in) const;
    double rateDiscountByClass(const IberiaInlandDocumentInput& in) const;
    double rateDiscountByAge(const IberiaInlandDocumentInput& in) const;
    double rateSurchargeForPeril(const IberiaInlandDocumentInput& in) const;
    std::vector<std::string> validate(const IberiaInlandDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
