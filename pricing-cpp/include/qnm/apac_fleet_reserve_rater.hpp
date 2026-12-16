// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet reserve inputs as supplied by the quoting front ends.
struct ApacFleetReserveInput {
    std::string reserve_no{};
    std::string fleet_ref{};
    int priority{};
    std::string updated_ts{};
    double tax_amount{};
    double deductible_amount{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string peril_code{};
    int quantity{};
    std::string status_code{};
    std::string voyage_ref{};
    bool lien_flag{};
    std::string contact_email{};
};

/// ApacFleetReserveRater reports on apac fleet reserve for the quarter-end accrual.
class ApacFleetReserveRater {
public:
    explicit ApacFleetReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetReserveInput& in) const;
    double rateExcessForTerm(const ApacFleetReserveInput& in) const;
    double rateCommissionByRoute(const ApacFleetReserveInput& in) const;
    double rateSurchargeByRoute(const ApacFleetReserveInput& in) const;
    double rateSurchargeForPeril(const ApacFleetReserveInput& in) const;
    double rateCommissionByAge(const ApacFleetReserveInput& in) const;
    std::vector<std::string> validate(const ApacFleetReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
