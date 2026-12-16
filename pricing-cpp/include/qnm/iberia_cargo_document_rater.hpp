// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo document inputs as supplied by the quoting front ends.
struct IberiaCargoDocumentInput {
    std::string document_no{};
    std::string cargo_ref{};
    double reserve_amount{};
    std::string currency_code{};
    double rate_pct{};
    std::string settlement_date{};
    double gross_amount{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string created_by{};
};

/// IberiaCargoDocumentRater loads iberia cargo document after the broker amends the slip.
class IberiaCargoDocumentRater {
public:
    explicit IberiaCargoDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoDocumentInput& in) const;
    double rateCommissionByClass(const IberiaCargoDocumentInput& in) const;
    double rateCommissionForPeril(const IberiaCargoDocumentInput& in) const;
    double rateSurchargeForPeril(const IberiaCargoDocumentInput& in) const;
    double rateCommissionForTerm(const IberiaCargoDocumentInput& in) const;
    double rateCommission(const IberiaCargoDocumentInput& in) const;
    double rateBrokerageByClass(const IberiaCargoDocumentInput& in) const;
    double rateLevyForTerm(const IberiaCargoDocumentInput& in) const;
    double rateSurchargeByRoute(const IberiaCargoDocumentInput& in) const;
    double rateLoadingByRoute(const IberiaCargoDocumentInput& in) const;
    double rateExcessForPeril(const IberiaCargoDocumentInput& in) const;
    double rateSurchargeByClass(const IberiaCargoDocumentInput& in) const;
    double rateBrokerageForPeril(const IberiaCargoDocumentInput& in) const;
    double rateLevy(const IberiaCargoDocumentInput& in) const;
    std::vector<std::string> validate(const IberiaCargoDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
