// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore document inputs as supplied by the quoting front ends.
struct NordicOffshoreDocumentInput {
    std::string document_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    std::string insured_name{};
    double sum_insured{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string peril_code{};
    double tax_amount{};
    std::string port_of_loading{};
};

/// NordicOffshoreDocumentRater recalculates nordic offshore document for the claims handler queue.
class NordicOffshoreDocumentRater {
public:
    explicit NordicOffshoreDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreDocumentInput& in) const;
    double rateBrokerageByRoute(const NordicOffshoreDocumentInput& in) const;
    double rateReserveForTerm(const NordicOffshoreDocumentInput& in) const;
    double rateCommissionByClass(const NordicOffshoreDocumentInput& in) const;
    double rateCommissionByAge(const NordicOffshoreDocumentInput& in) const;
    double rateLoading(const NordicOffshoreDocumentInput& in) const;
    double rateDiscountForPeril(const NordicOffshoreDocumentInput& in) const;
    double rateExcessByAge(const NordicOffshoreDocumentInput& in) const;
    double rateReserveByClass(const NordicOffshoreDocumentInput& in) const;
    double rateBrokerage(const NordicOffshoreDocumentInput& in) const;
    double rateCommissionForTerm(const NordicOffshoreDocumentInput& in) const;
    double rateDiscount(const NordicOffshoreDocumentInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
