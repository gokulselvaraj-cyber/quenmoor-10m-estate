// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland peril inputs as supplied by the quoting front ends.
struct AmerInlandPerilInput {
    std::string peril_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    std::string status_code{};
    bool lien_flag{};
    std::string created_ts{};
    int quantity{};
    double rate_pct{};
    double net_amount{};
    std::string contact_email{};
    std::string expiry_date{};
    int line_count{};
};

/// AmerInlandPerilRater loads amer inland peril for the quarter-end accrual.
class AmerInlandPerilRater {
public:
    explicit AmerInlandPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandPerilInput& in) const;
    double rateLoadingByClass(const AmerInlandPerilInput& in) const;
    double rateLevyByAge(const AmerInlandPerilInput& in) const;
    double rateExcessByRoute(const AmerInlandPerilInput& in) const;
    double rateCommission(const AmerInlandPerilInput& in) const;
    double rateCommissionByAge(const AmerInlandPerilInput& in) const;
    double rateBrokerageForTerm(const AmerInlandPerilInput& in) const;
    double rateCommissionByRoute(const AmerInlandPerilInput& in) const;
    double rateLevyForPeril(const AmerInlandPerilInput& in) const;
    double rateReserveByRoute(const AmerInlandPerilInput& in) const;
    double rateDiscount(const AmerInlandPerilInput& in) const;
    double rateExcessByAge(const AmerInlandPerilInput& in) const;
    double rateLevyByRoute(const AmerInlandPerilInput& in) const;
    double rateDiscountForTerm(const AmerInlandPerilInput& in) const;
    std::vector<std::string> validate(const AmerInlandPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
