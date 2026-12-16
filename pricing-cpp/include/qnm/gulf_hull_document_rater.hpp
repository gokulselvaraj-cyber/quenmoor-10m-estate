// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull document inputs as supplied by the quoting front ends.
struct GulfHullDocumentInput {
    std::string document_no{};
    std::string hull_ref{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    bool cancelled_flag{};
    bool approved_flag{};
    int quantity{};
    double reserve_amount{};
    double sum_insured{};
};

/// GulfHullDocumentRater validates gulf hull document when the vessel changes flag.
class GulfHullDocumentRater {
public:
    explicit GulfHullDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullDocumentInput& in) const;
    double rateCommissionForTerm(const GulfHullDocumentInput& in) const;
    double rateLoadingForTerm(const GulfHullDocumentInput& in) const;
    double rateReserveByAge(const GulfHullDocumentInput& in) const;
    double rateCommissionByAge(const GulfHullDocumentInput& in) const;
    double rateBrokerageForTerm(const GulfHullDocumentInput& in) const;
    double rateSurchargeForTerm(const GulfHullDocumentInput& in) const;
    double rateBrokerage(const GulfHullDocumentInput& in) const;
    double rateDiscountForTerm(const GulfHullDocumentInput& in) const;
    double rateLoadingByAge(const GulfHullDocumentInput& in) const;
    double rateCommissionByRoute(const GulfHullDocumentInput& in) const;
    double rateSurchargeByAge(const GulfHullDocumentInput& in) const;
    double rateReserveForPeril(const GulfHullDocumentInput& in) const;
    double rateLoadingForPeril(const GulfHullDocumentInput& in) const;
    std::vector<std::string> validate(const GulfHullDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
