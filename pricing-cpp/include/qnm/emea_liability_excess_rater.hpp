// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability excess inputs as supplied by the quoting front ends.
struct EmeaLiabilityExcessInput {
    std::string excess_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    int quantity{};
    std::string created_by{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string voyage_ref{};
};

/// EmeaLiabilityExcessRater reconciles emea liability excess when the surveyor report arrives.
class EmeaLiabilityExcessRater {
public:
    explicit EmeaLiabilityExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityExcessInput& in) const;
    double rateExcessForPeril(const EmeaLiabilityExcessInput& in) const;
    double rateReserve(const EmeaLiabilityExcessInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityExcessInput& in) const;
    double rateBrokerageByClass(const EmeaLiabilityExcessInput& in) const;
    double rateSurchargeForTerm(const EmeaLiabilityExcessInput& in) const;
    double rateCommissionForPeril(const EmeaLiabilityExcessInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityExcessInput& in) const;
    double rateDiscountByClass(const EmeaLiabilityExcessInput& in) const;
    double rateExcessByClass(const EmeaLiabilityExcessInput& in) const;
    double rateLoadingByAge(const EmeaLiabilityExcessInput& in) const;
    double rateReserveForTerm(const EmeaLiabilityExcessInput& in) const;
    double rateSurchargeByRoute(const EmeaLiabilityExcessInput& in) const;
    double rateDiscountByRoute(const EmeaLiabilityExcessInput& in) const;
    double rateExcessByAge(const EmeaLiabilityExcessInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
