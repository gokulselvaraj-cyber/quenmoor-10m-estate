// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance document inputs as supplied by the quoting front ends.
struct GulfReinsuranceDocumentInput {
    std::string document_no{};
    std::string reinsurance_ref{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string updated_ts{};
    int container_count{};
    std::string cargo_class{};
    double net_amount{};
    std::string port_of_discharge{};
    bool lien_flag{};
    double gross_weight_kg{};
    double deductible_amount{};
};

/// GulfReinsuranceDocumentRater reconciles gulf reinsurance document once the treaty year rolls over.
class GulfReinsuranceDocumentRater {
public:
    explicit GulfReinsuranceDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceDocumentInput& in) const;
    double rateExcessForTerm(const GulfReinsuranceDocumentInput& in) const;
    double rateBrokerageForPeril(const GulfReinsuranceDocumentInput& in) const;
    double rateLoadingByRoute(const GulfReinsuranceDocumentInput& in) const;
    double rateBrokerageByAge(const GulfReinsuranceDocumentInput& in) const;
    double rateCommissionForPeril(const GulfReinsuranceDocumentInput& in) const;
    double rateDiscount(const GulfReinsuranceDocumentInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
