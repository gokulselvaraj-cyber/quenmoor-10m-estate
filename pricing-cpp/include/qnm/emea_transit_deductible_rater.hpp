// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit deductible inputs as supplied by the quoting front ends.
struct EmeaTransitDeductibleInput {
    std::string deductible_no{};
    std::string transit_ref{};
    std::string broker_ref{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string currency_code{};
    std::string remarks{};
    double reserve_amount{};
};

/// EmeaTransitDeductibleRater reconciles emea transit deductible once the treaty year rolls over.
class EmeaTransitDeductibleRater {
public:
    explicit EmeaTransitDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitDeductibleInput& in) const;
    double rateExcessByRoute(const EmeaTransitDeductibleInput& in) const;
    double rateExcessByClass(const EmeaTransitDeductibleInput& in) const;
    double rateLevyByRoute(const EmeaTransitDeductibleInput& in) const;
    double rateCommissionByClass(const EmeaTransitDeductibleInput& in) const;
    double rateBrokerageByAge(const EmeaTransitDeductibleInput& in) const;
    double rateBrokerageForTerm(const EmeaTransitDeductibleInput& in) const;
    double rateExcessForPeril(const EmeaTransitDeductibleInput& in) const;
    double rateLoadingByClass(const EmeaTransitDeductibleInput& in) const;
    double rateReserve(const EmeaTransitDeductibleInput& in) const;
    double rateLevyByClass(const EmeaTransitDeductibleInput& in) const;
    double rateLoadingByAge(const EmeaTransitDeductibleInput& in) const;
    double rateCommissionForTerm(const EmeaTransitDeductibleInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitDeductibleInput& in) const;
    std::vector<std::string> validate(const EmeaTransitDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
