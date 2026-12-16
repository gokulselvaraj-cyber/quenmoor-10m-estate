// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project document inputs as supplied by the quoting front ends.
struct IberiaProjectDocumentInput {
    std::string document_no{};
    std::string project_ref{};
    std::string treaty_ref{};
    int container_count{};
    std::string currency_code{};
    double deductible_amount{};
    double net_amount{};
    std::string vessel_name{};
    double sum_insured{};
    std::string peril_code{};
};

/// IberiaProjectDocumentRater enriches iberia project document before it reaches the ledger.
class IberiaProjectDocumentRater {
public:
    explicit IberiaProjectDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectDocumentInput& in) const;
    double rateReserveForPeril(const IberiaProjectDocumentInput& in) const;
    double rateDiscountForPeril(const IberiaProjectDocumentInput& in) const;
    double rateReserveByAge(const IberiaProjectDocumentInput& in) const;
    double rateSurchargeByRoute(const IberiaProjectDocumentInput& in) const;
    std::vector<std::string> validate(const IberiaProjectDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
