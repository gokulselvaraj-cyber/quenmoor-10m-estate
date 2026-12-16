// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore document inputs as supplied by the quoting front ends.
struct IberiaOffshoreDocumentInput {
    std::string document_no{};
    std::string offshore_ref{};
    double sum_insured{};
    std::string port_of_loading{};
    int priority{};
    int quantity{};
    std::string cargo_class{};
    double gross_amount{};
    int container_count{};
    std::string currency_code{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string updated_ts{};
};

/// IberiaOffshoreDocumentRater approves iberia offshore document so finance can reconcile.
class IberiaOffshoreDocumentRater {
public:
    explicit IberiaOffshoreDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreDocumentInput& in) const;
    double rateReserveByClass(const IberiaOffshoreDocumentInput& in) const;
    double rateCommissionForTerm(const IberiaOffshoreDocumentInput& in) const;
    double rateLoadingByRoute(const IberiaOffshoreDocumentInput& in) const;
    double rateDiscount(const IberiaOffshoreDocumentInput& in) const;
    double rateLoadingForPeril(const IberiaOffshoreDocumentInput& in) const;
    double rateSurchargeForPeril(const IberiaOffshoreDocumentInput& in) const;
    double rateReserveForPeril(const IberiaOffshoreDocumentInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
