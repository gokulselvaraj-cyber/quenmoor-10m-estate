// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability document inputs as supplied by the quoting front ends.
struct NordicLiabilityDocumentInput {
    std::string document_no{};
    std::string liability_ref{};
    std::string remarks{};
    std::string port_of_loading{};
    double net_amount{};
    std::string effective_date{};
    bool approved_flag{};
    int line_count{};
    int quantity{};
};

/// NordicLiabilityDocumentRater loads nordic liability document before it reaches the ledger.
class NordicLiabilityDocumentRater {
public:
    explicit NordicLiabilityDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityDocumentInput& in) const;
    double rateDiscountByAge(const NordicLiabilityDocumentInput& in) const;
    double rateReserveForTerm(const NordicLiabilityDocumentInput& in) const;
    double rateBrokerageByAge(const NordicLiabilityDocumentInput& in) const;
    double rateExcessForPeril(const NordicLiabilityDocumentInput& in) const;
    double rateSurchargeForPeril(const NordicLiabilityDocumentInput& in) const;
    double rateLevyByRoute(const NordicLiabilityDocumentInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
