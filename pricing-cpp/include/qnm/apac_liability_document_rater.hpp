// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability document inputs as supplied by the quoting front ends.
struct ApacLiabilityDocumentInput {
    std::string document_no{};
    std::string liability_ref{};
    bool lien_flag{};
    std::string country_code{};
    std::string broker_ref{};
    int quantity{};
    std::string created_ts{};
    std::string cargo_class{};
    int priority{};
    std::string port_of_discharge{};
    double deductible_amount{};
    int container_count{};
    std::string effective_date{};
};

/// ApacLiabilityDocumentRater reconciles apac liability document for the quarter-end accrual.
class ApacLiabilityDocumentRater {
public:
    explicit ApacLiabilityDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityDocumentInput& in) const;
    double rateDiscountByAge(const ApacLiabilityDocumentInput& in) const;
    double rateReserveForPeril(const ApacLiabilityDocumentInput& in) const;
    double rateCommissionByRoute(const ApacLiabilityDocumentInput& in) const;
    double rateSurchargeForPeril(const ApacLiabilityDocumentInput& in) const;
    double rateExcess(const ApacLiabilityDocumentInput& in) const;
    double rateDiscountForTerm(const ApacLiabilityDocumentInput& in) const;
    double rateExcessByRoute(const ApacLiabilityDocumentInput& in) const;
    double rateLevyByAge(const ApacLiabilityDocumentInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityDocumentInput& in) const;
    double rateReserveByClass(const ApacLiabilityDocumentInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
