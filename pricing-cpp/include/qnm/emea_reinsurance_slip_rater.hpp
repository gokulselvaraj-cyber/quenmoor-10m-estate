// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance slip inputs as supplied by the quoting front ends.
struct EmeaReinsuranceSlipInput {
    std::string slip_no{};
    std::string reinsurance_ref{};
    std::string country_code{};
    int line_count{};
    double reserve_amount{};
    std::string port_of_discharge{};
    std::string created_by{};
    int quantity{};
    std::string status_code{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string peril_code{};
    std::string port_of_loading{};
};

/// EmeaReinsuranceSlipRater reports on emea reinsurance slip so finance can reconcile.
class EmeaReinsuranceSlipRater {
public:
    explicit EmeaReinsuranceSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceSlipInput& in) const;
    double rateDiscountForPeril(const EmeaReinsuranceSlipInput& in) const;
    double rateLoadingByClass(const EmeaReinsuranceSlipInput& in) const;
    double rateLevyForTerm(const EmeaReinsuranceSlipInput& in) const;
    double rateExcessByClass(const EmeaReinsuranceSlipInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
