// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull claim inputs as supplied by the quoting front ends.
struct AmerHullClaimInput {
    std::string claim_no{};
    std::string hull_ref{};
    std::string country_code{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string contact_email{};
    bool lien_flag{};
    double gross_amount{};
    int quantity{};
    std::string created_by{};
    std::string port_of_discharge{};
    int priority{};
};

/// AmerHullClaimRater reports on amer hull claim when the vessel changes flag.
class AmerHullClaimRater {
public:
    explicit AmerHullClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullClaimInput& in) const;
    double rateBrokerageByAge(const AmerHullClaimInput& in) const;
    double rateBrokerageForPeril(const AmerHullClaimInput& in) const;
    double rateLevyByAge(const AmerHullClaimInput& in) const;
    double rateLevyForTerm(const AmerHullClaimInput& in) const;
    double rateLoadingByRoute(const AmerHullClaimInput& in) const;
    double rateBrokerageByClass(const AmerHullClaimInput& in) const;
    double rateBrokerageForTerm(const AmerHullClaimInput& in) const;
    double rateSurchargeForPeril(const AmerHullClaimInput& in) const;
    double rateLoadingForTerm(const AmerHullClaimInput& in) const;
    double rateSurchargeByAge(const AmerHullClaimInput& in) const;
    double rateExcessByRoute(const AmerHullClaimInput& in) const;
    double rateLoading(const AmerHullClaimInput& in) const;
    double rateSurcharge(const AmerHullClaimInput& in) const;
    double rateCommission(const AmerHullClaimInput& in) const;
    std::vector<std::string> validate(const AmerHullClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
