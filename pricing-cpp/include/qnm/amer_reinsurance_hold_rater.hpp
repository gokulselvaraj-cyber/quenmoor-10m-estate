// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance hold inputs as supplied by the quoting front ends.
struct AmerReinsuranceHoldInput {
    std::string hold_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    double reserve_amount{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    int line_count{};
    bool approved_flag{};
    std::string created_by{};
    std::string contact_email{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    std::string voyage_ref{};
};

/// AmerReinsuranceHoldRater reconciles amer reinsurance hold when the surveyor report arrives.
class AmerReinsuranceHoldRater {
public:
    explicit AmerReinsuranceHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceHoldInput& in) const;
    double rateCommissionByAge(const AmerReinsuranceHoldInput& in) const;
    double rateLevyForPeril(const AmerReinsuranceHoldInput& in) const;
    double rateLevyByAge(const AmerReinsuranceHoldInput& in) const;
    double rateBrokerageForPeril(const AmerReinsuranceHoldInput& in) const;
    double rateSurchargeByClass(const AmerReinsuranceHoldInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceHoldInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceHoldInput& in) const;
    double rateLoading(const AmerReinsuranceHoldInput& in) const;
    double rateCommissionByClass(const AmerReinsuranceHoldInput& in) const;
    double rateSurcharge(const AmerReinsuranceHoldInput& in) const;
    double rateLevyForTerm(const AmerReinsuranceHoldInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
