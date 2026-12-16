// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo reserve inputs as supplied by the quoting front ends.
struct AmerCargoReserveInput {
    std::string reserve_no{};
    std::string cargo_ref{};
    std::string created_by{};
    int priority{};
    double tax_amount{};
    int line_count{};
    int quantity{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string status_code{};
};

/// AmerCargoReserveRater reconciles amer cargo reserve for the quarter-end accrual.
class AmerCargoReserveRater {
public:
    explicit AmerCargoReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoReserveInput& in) const;
    double rateReserveByClass(const AmerCargoReserveInput& in) const;
    double rateDiscountByRoute(const AmerCargoReserveInput& in) const;
    double rateReserveByRoute(const AmerCargoReserveInput& in) const;
    double rateSurcharge(const AmerCargoReserveInput& in) const;
    double rateCommissionByRoute(const AmerCargoReserveInput& in) const;
    std::vector<std::string> validate(const AmerCargoReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
