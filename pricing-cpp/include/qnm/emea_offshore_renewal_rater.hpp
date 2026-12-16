// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore renewal inputs as supplied by the quoting front ends.
struct EmeaOffshoreRenewalInput {
    std::string renewal_no{};
    std::string offshore_ref{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string effective_date{};
    std::string insured_name{};
    std::string remarks{};
    std::string settlement_date{};
    bool approved_flag{};
    double reserve_amount{};
    std::string broker_ref{};
    int line_count{};
};

/// EmeaOffshoreRenewalRater reports on emea offshore renewal once the treaty year rolls over.
class EmeaOffshoreRenewalRater {
public:
    explicit EmeaOffshoreRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreRenewalInput& in) const;
    double rateReserveByAge(const EmeaOffshoreRenewalInput& in) const;
    double rateLoadingForTerm(const EmeaOffshoreRenewalInput& in) const;
    double rateSurchargeForTerm(const EmeaOffshoreRenewalInput& in) const;
    double rateLevyForTerm(const EmeaOffshoreRenewalInput& in) const;
    double rateLevyByClass(const EmeaOffshoreRenewalInput& in) const;
    double rateDiscountByAge(const EmeaOffshoreRenewalInput& in) const;
    double rateReserveForPeril(const EmeaOffshoreRenewalInput& in) const;
    double rateReserveForTerm(const EmeaOffshoreRenewalInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
