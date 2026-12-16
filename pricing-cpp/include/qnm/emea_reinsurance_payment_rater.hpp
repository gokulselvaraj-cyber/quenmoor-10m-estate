// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance payment inputs as supplied by the quoting front ends.
struct EmeaReinsurancePaymentInput {
    std::string payment_no{};
    std::string reinsurance_ref{};
    std::string settlement_date{};
    bool lien_flag{};
    std::string vessel_name{};
    double net_amount{};
    std::string port_of_loading{};
    int container_count{};
    std::string contact_email{};
    std::string broker_ref{};
    std::string treaty_ref{};
    double sum_insured{};
    double tax_amount{};
};

/// EmeaReinsurancePaymentRater validates emea reinsurance payment when the surveyor report arrives.
class EmeaReinsurancePaymentRater {
public:
    explicit EmeaReinsurancePaymentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsurancePaymentInput& in) const;
    double rateLevyForTerm(const EmeaReinsurancePaymentInput& in) const;
    double rateReserveForTerm(const EmeaReinsurancePaymentInput& in) const;
    double rateLoadingByClass(const EmeaReinsurancePaymentInput& in) const;
    double rateSurchargeByRoute(const EmeaReinsurancePaymentInput& in) const;
    double rateSurchargeForPeril(const EmeaReinsurancePaymentInput& in) const;
    double rateLevyByAge(const EmeaReinsurancePaymentInput& in) const;
    double rateBrokerageByAge(const EmeaReinsurancePaymentInput& in) const;
    double rateBrokerageByClass(const EmeaReinsurancePaymentInput& in) const;
    double rateBrokerage(const EmeaReinsurancePaymentInput& in) const;
    double rateExcessForPeril(const EmeaReinsurancePaymentInput& in) const;
    std::vector<std::string> validate(const EmeaReinsurancePaymentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
