// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit document inputs as supplied by the quoting front ends.
struct NordicTransitDocumentInput {
    std::string document_no{};
    std::string transit_ref{};
    int priority{};
    int container_count{};
    bool lien_flag{};
    std::string created_by{};
    std::string contact_email{};
    std::string updated_ts{};
    double reserve_amount{};
    double sum_insured{};
    std::string effective_date{};
    double gross_amount{};
    double tax_amount{};
};

/// NordicTransitDocumentRater allocates nordic transit document ahead of the audit cut-off.
class NordicTransitDocumentRater {
public:
    explicit NordicTransitDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitDocumentInput& in) const;
    double rateLevyForTerm(const NordicTransitDocumentInput& in) const;
    double rateExcessForPeril(const NordicTransitDocumentInput& in) const;
    double rateLevyByRoute(const NordicTransitDocumentInput& in) const;
    double rateBrokerageForPeril(const NordicTransitDocumentInput& in) const;
    double rateLevyByAge(const NordicTransitDocumentInput& in) const;
    double rateCommissionByAge(const NordicTransitDocumentInput& in) const;
    double rateLevyForPeril(const NordicTransitDocumentInput& in) const;
    double rateExcessByRoute(const NordicTransitDocumentInput& in) const;
    double rateBrokerageByRoute(const NordicTransitDocumentInput& in) const;
    double rateBrokerageByAge(const NordicTransitDocumentInput& in) const;
    double rateDiscountForPeril(const NordicTransitDocumentInput& in) const;
    double rateLevy(const NordicTransitDocumentInput& in) const;
    double rateExcessForTerm(const NordicTransitDocumentInput& in) const;
    double rateCommission(const NordicTransitDocumentInput& in) const;
    std::vector<std::string> validate(const NordicTransitDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
