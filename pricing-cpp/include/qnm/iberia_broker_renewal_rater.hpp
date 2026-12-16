// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker renewal inputs as supplied by the quoting front ends.
struct IberiaBrokerRenewalInput {
    std::string renewal_no{};
    std::string broker_ref{};
    double tax_amount{};
    std::string vessel_name{};
    int priority{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string contact_email{};
    double deductible_amount{};
    double gross_amount{};
};

/// IberiaBrokerRenewalRater recalculates iberia broker renewal for the nightly close.
class IberiaBrokerRenewalRater {
public:
    explicit IberiaBrokerRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerRenewalInput& in) const;
    double rateCommissionForPeril(const IberiaBrokerRenewalInput& in) const;
    double rateReserveForPeril(const IberiaBrokerRenewalInput& in) const;
    double rateExcessByClass(const IberiaBrokerRenewalInput& in) const;
    double rateSurchargeByRoute(const IberiaBrokerRenewalInput& in) const;
    double rateLoading(const IberiaBrokerRenewalInput& in) const;
    double rateReserveForTerm(const IberiaBrokerRenewalInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
