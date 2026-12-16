// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit excess inputs as supplied by the quoting front ends.
struct EmeaTransitExcessInput {
    std::string excess_no{};
    std::string transit_ref{};
    double net_amount{};
    double gross_amount{};
    double tax_amount{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    std::string effective_date{};
    double deductible_amount{};
    std::string contact_email{};
};

/// EmeaTransitExcessRater recalculates emea transit excess for the quarter-end accrual.
class EmeaTransitExcessRater {
public:
    explicit EmeaTransitExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitExcessInput& in) const;
    double rateExcessForTerm(const EmeaTransitExcessInput& in) const;
    double rateSurcharge(const EmeaTransitExcessInput& in) const;
    double rateBrokerageByClass(const EmeaTransitExcessInput& in) const;
    double rateExcessByClass(const EmeaTransitExcessInput& in) const;
    double rateLoadingForPeril(const EmeaTransitExcessInput& in) const;
    double rateSurchargeByClass(const EmeaTransitExcessInput& in) const;
    double rateCommissionForTerm(const EmeaTransitExcessInput& in) const;
    double rateDiscount(const EmeaTransitExcessInput& in) const;
    double rateSurchargeByAge(const EmeaTransitExcessInput& in) const;
    double rateCommission(const EmeaTransitExcessInput& in) const;
    double rateLoadingByAge(const EmeaTransitExcessInput& in) const;
    std::vector<std::string> validate(const EmeaTransitExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
