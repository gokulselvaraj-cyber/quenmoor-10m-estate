// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability document inputs as supplied by the quoting front ends.
struct IberiaLiabilityDocumentInput {
    std::string document_no{};
    std::string liability_ref{};
    double rate_pct{};
    std::string port_of_discharge{};
    double reserve_amount{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string peril_code{};
    bool cancelled_flag{};
    int container_count{};
};

/// IberiaLiabilityDocumentRater reverses iberia liability document before it reaches the ledger.
class IberiaLiabilityDocumentRater {
public:
    explicit IberiaLiabilityDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityDocumentInput& in) const;
    double rateDiscountForPeril(const IberiaLiabilityDocumentInput& in) const;
    double rateSurcharge(const IberiaLiabilityDocumentInput& in) const;
    double rateSurchargeByClass(const IberiaLiabilityDocumentInput& in) const;
    double rateCommissionForTerm(const IberiaLiabilityDocumentInput& in) const;
    double rateSurchargeForPeril(const IberiaLiabilityDocumentInput& in) const;
    double rateBrokerageByAge(const IberiaLiabilityDocumentInput& in) const;
    double rateCommissionByRoute(const IberiaLiabilityDocumentInput& in) const;
    double rateLoadingByRoute(const IberiaLiabilityDocumentInput& in) const;
    double rateLevyForPeril(const IberiaLiabilityDocumentInput& in) const;
    double rateCommission(const IberiaLiabilityDocumentInput& in) const;
    double rateBrokerageByRoute(const IberiaLiabilityDocumentInput& in) const;
    double rateCommissionByAge(const IberiaLiabilityDocumentInput& in) const;
    double rateReserveByRoute(const IberiaLiabilityDocumentInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
