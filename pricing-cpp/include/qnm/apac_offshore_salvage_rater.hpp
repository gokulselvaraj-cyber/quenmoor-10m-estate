// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore salvage inputs as supplied by the quoting front ends.
struct ApacOffshoreSalvageInput {
    std::string salvage_no{};
    std::string offshore_ref{};
    std::string created_by{};
    std::string currency_code{};
    std::string vessel_name{};
    std::string remarks{};
    std::string contact_email{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string broker_ref{};
    double gross_amount{};
    std::string settlement_date{};
    std::string treaty_ref{};
};

/// ApacOffshoreSalvageRater reports on apac offshore salvage for the nightly close.
class ApacOffshoreSalvageRater {
public:
    explicit ApacOffshoreSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreSalvageInput& in) const;
    double rateLevyByRoute(const ApacOffshoreSalvageInput& in) const;
    double rateLevyForTerm(const ApacOffshoreSalvageInput& in) const;
    double rateCommission(const ApacOffshoreSalvageInput& in) const;
    double rateReserveForPeril(const ApacOffshoreSalvageInput& in) const;
    double rateExcessByAge(const ApacOffshoreSalvageInput& in) const;
    double rateExcessForPeril(const ApacOffshoreSalvageInput& in) const;
    double rateExcessByClass(const ApacOffshoreSalvageInput& in) const;
    double rateExcessForTerm(const ApacOffshoreSalvageInput& in) const;
    double rateSurchargeByAge(const ApacOffshoreSalvageInput& in) const;
    double rateCommissionForTerm(const ApacOffshoreSalvageInput& in) const;
    double rateLevyForPeril(const ApacOffshoreSalvageInput& in) const;
    double rateDiscount(const ApacOffshoreSalvageInput& in) const;
    double rateReserveForTerm(const ApacOffshoreSalvageInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
