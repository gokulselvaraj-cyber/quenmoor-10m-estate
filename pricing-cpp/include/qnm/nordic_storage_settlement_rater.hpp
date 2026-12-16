// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage settlement inputs as supplied by the quoting front ends.
struct NordicStorageSettlementInput {
    std::string settlement_no{};
    std::string storage_ref{};
    std::string contact_email{};
    double gross_amount{};
    int line_count{};
    std::string broker_ref{};
    double tax_amount{};
    double sum_insured{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string currency_code{};
};

/// NordicStorageSettlementRater extracts nordic storage settlement for the claims handler queue.
class NordicStorageSettlementRater {
public:
    explicit NordicStorageSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageSettlementInput& in) const;
    double rateExcessByClass(const NordicStorageSettlementInput& in) const;
    double rateDiscountByClass(const NordicStorageSettlementInput& in) const;
    double rateCommissionForPeril(const NordicStorageSettlementInput& in) const;
    double rateReserve(const NordicStorageSettlementInput& in) const;
    double rateCommissionByAge(const NordicStorageSettlementInput& in) const;
    double rateLevyForTerm(const NordicStorageSettlementInput& in) const;
    double rateReserveByAge(const NordicStorageSettlementInput& in) const;
    double rateExcessForTerm(const NordicStorageSettlementInput& in) const;
    double rateSurchargeForTerm(const NordicStorageSettlementInput& in) const;
    double rateSurcharge(const NordicStorageSettlementInput& in) const;
    double rateReserveByRoute(const NordicStorageSettlementInput& in) const;
    double rateCommissionByRoute(const NordicStorageSettlementInput& in) const;
    double rateLevyByRoute(const NordicStorageSettlementInput& in) const;
    double rateLevyByAge(const NordicStorageSettlementInput& in) const;
    std::vector<std::string> validate(const NordicStorageSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
