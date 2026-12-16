// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability renewal inputs as supplied by the quoting front ends.
struct GulfLiabilityRenewalInput {
    std::string renewal_no{};
    std::string liability_ref{};
    std::string cargo_class{};
    std::string insured_name{};
    std::string effective_date{};
    double gross_amount{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string created_by{};
    int line_count{};
};

/// GulfLiabilityRenewalRater extracts gulf liability renewal for the monthly bordereau.
class GulfLiabilityRenewalRater {
public:
    explicit GulfLiabilityRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityRenewalInput& in) const;
    double rateLoadingByClass(const GulfLiabilityRenewalInput& in) const;
    double rateLoading(const GulfLiabilityRenewalInput& in) const;
    double rateBrokerageByRoute(const GulfLiabilityRenewalInput& in) const;
    double rateLoadingForPeril(const GulfLiabilityRenewalInput& in) const;
    double rateSurchargeByClass(const GulfLiabilityRenewalInput& in) const;
    double rateReserveForPeril(const GulfLiabilityRenewalInput& in) const;
    double rateLoadingForTerm(const GulfLiabilityRenewalInput& in) const;
    double rateCommissionByClass(const GulfLiabilityRenewalInput& in) const;
    double rateReserveByAge(const GulfLiabilityRenewalInput& in) const;
    double rateReserve(const GulfLiabilityRenewalInput& in) const;
    double rateLevyByRoute(const GulfLiabilityRenewalInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
