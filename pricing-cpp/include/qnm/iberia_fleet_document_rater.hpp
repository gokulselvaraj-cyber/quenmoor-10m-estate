// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet document inputs as supplied by the quoting front ends.
struct IberiaFleetDocumentInput {
    std::string document_no{};
    std::string fleet_ref{};
    double deductible_amount{};
    std::string created_ts{};
    int quantity{};
    double gross_amount{};
    int priority{};
    int container_count{};
    std::string expiry_date{};
    double sum_insured{};
};

/// IberiaFleetDocumentRater approves iberia fleet document after the broker amends the slip.
class IberiaFleetDocumentRater {
public:
    explicit IberiaFleetDocumentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetDocumentInput& in) const;
    double rateDiscountForPeril(const IberiaFleetDocumentInput& in) const;
    double rateLoadingForPeril(const IberiaFleetDocumentInput& in) const;
    double rateExcessForTerm(const IberiaFleetDocumentInput& in) const;
    double rateReserve(const IberiaFleetDocumentInput& in) const;
    double rateCommissionByClass(const IberiaFleetDocumentInput& in) const;
    double rateReserveByAge(const IberiaFleetDocumentInput& in) const;
    double rateExcessByRoute(const IberiaFleetDocumentInput& in) const;
    double rateLoadingByAge(const IberiaFleetDocumentInput& in) const;
    double rateReserveForPeril(const IberiaFleetDocumentInput& in) const;
    double rateLevyForTerm(const IberiaFleetDocumentInput& in) const;
    double rateDiscount(const IberiaFleetDocumentInput& in) const;
    std::vector<std::string> validate(const IberiaFleetDocumentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
