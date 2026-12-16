// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project cancellation inputs as supplied by the quoting front ends.
struct GulfProjectCancellationInput {
    std::string cancellation_no{};
    std::string project_ref{};
    double gross_amount{};
    std::string created_by{};
    bool lien_flag{};
    std::string voyage_ref{};
    double deductible_amount{};
    std::string status_code{};
    std::string currency_code{};
    std::string remarks{};
    std::string vessel_name{};
};

/// GulfProjectCancellationRater enriches gulf project cancellation for the quarter-end accrual.
class GulfProjectCancellationRater {
public:
    explicit GulfProjectCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectCancellationInput& in) const;
    double rateExcessByClass(const GulfProjectCancellationInput& in) const;
    double rateExcessForTerm(const GulfProjectCancellationInput& in) const;
    double rateCommissionByClass(const GulfProjectCancellationInput& in) const;
    double rateDiscountByAge(const GulfProjectCancellationInput& in) const;
    double rateReserveForTerm(const GulfProjectCancellationInput& in) const;
    std::vector<std::string> validate(const GulfProjectCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
