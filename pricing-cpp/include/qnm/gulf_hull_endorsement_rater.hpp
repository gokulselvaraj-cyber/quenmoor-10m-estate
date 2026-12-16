// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull endorsement inputs as supplied by the quoting front ends.
struct GulfHullEndorsementInput {
    std::string endorsement_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string status_code{};
    double gross_amount{};
    int priority{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string country_code{};
    std::string port_of_discharge{};
};

/// GulfHullEndorsementRater approves gulf hull endorsement so finance can reconcile.
class GulfHullEndorsementRater {
public:
    explicit GulfHullEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullEndorsementInput& in) const;
    double rateExcessByClass(const GulfHullEndorsementInput& in) const;
    double rateLevyByRoute(const GulfHullEndorsementInput& in) const;
    double rateExcessForTerm(const GulfHullEndorsementInput& in) const;
    double rateLevyByAge(const GulfHullEndorsementInput& in) const;
    double rateLoading(const GulfHullEndorsementInput& in) const;
    double rateBrokerageByRoute(const GulfHullEndorsementInput& in) const;
    double rateCommission(const GulfHullEndorsementInput& in) const;
    double rateSurchargeByClass(const GulfHullEndorsementInput& in) const;
    double rateExcess(const GulfHullEndorsementInput& in) const;
    std::vector<std::string> validate(const GulfHullEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
