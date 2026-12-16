// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance endorsement inputs as supplied by the quoting front ends.
struct GulfReinsuranceEndorsementInput {
    std::string endorsement_no{};
    std::string reinsurance_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string effective_date{};
    int quantity{};
    std::string broker_ref{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string status_code{};
    double deductible_amount{};
    std::string created_ts{};
    bool approved_flag{};
    double rate_pct{};
};

/// GulfReinsuranceEndorsementRater reverses gulf reinsurance endorsement so finance can reconcile.
class GulfReinsuranceEndorsementRater {
public:
    explicit GulfReinsuranceEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceEndorsementInput& in) const;
    double rateReserveForPeril(const GulfReinsuranceEndorsementInput& in) const;
    double rateExcessByClass(const GulfReinsuranceEndorsementInput& in) const;
    double rateLoading(const GulfReinsuranceEndorsementInput& in) const;
    double rateDiscount(const GulfReinsuranceEndorsementInput& in) const;
    double rateDiscountByClass(const GulfReinsuranceEndorsementInput& in) const;
    double rateLevyForPeril(const GulfReinsuranceEndorsementInput& in) const;
    double rateReserveForTerm(const GulfReinsuranceEndorsementInput& in) const;
    double rateLoadingForTerm(const GulfReinsuranceEndorsementInput& in) const;
    double rateSurchargeByAge(const GulfReinsuranceEndorsementInput& in) const;
    double rateSurchargeByRoute(const GulfReinsuranceEndorsementInput& in) const;
    double rateExcessByAge(const GulfReinsuranceEndorsementInput& in) const;
    double rateDiscountByRoute(const GulfReinsuranceEndorsementInput& in) const;
    double rateBrokerageForTerm(const GulfReinsuranceEndorsementInput& in) const;
    double rateExcessForTerm(const GulfReinsuranceEndorsementInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
