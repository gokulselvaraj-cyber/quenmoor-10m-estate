// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance cession inputs as supplied by the quoting front ends.
struct AmerReinsuranceCessionInput {
    std::string cession_no{};
    std::string reinsurance_ref{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    bool approved_flag{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string effective_date{};
    std::string currency_code{};
};

/// AmerReinsuranceCessionRater extracts amer reinsurance cession before it reaches the ledger.
class AmerReinsuranceCessionRater {
public:
    explicit AmerReinsuranceCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceCessionInput& in) const;
    double rateLoadingByAge(const AmerReinsuranceCessionInput& in) const;
    double rateLevy(const AmerReinsuranceCessionInput& in) const;
    double rateDiscountByAge(const AmerReinsuranceCessionInput& in) const;
    double rateExcess(const AmerReinsuranceCessionInput& in) const;
    double rateDiscountByClass(const AmerReinsuranceCessionInput& in) const;
    double rateLevyByAge(const AmerReinsuranceCessionInput& in) const;
    double rateSurchargeForPeril(const AmerReinsuranceCessionInput& in) const;
    double rateExcessForTerm(const AmerReinsuranceCessionInput& in) const;
    double rateCommissionByRoute(const AmerReinsuranceCessionInput& in) const;
    double rateCommissionByClass(const AmerReinsuranceCessionInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
