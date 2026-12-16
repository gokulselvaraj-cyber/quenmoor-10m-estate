// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker endorsement inputs as supplied by the quoting front ends.
struct NordicBrokerEndorsementInput {
    std::string endorsement_no{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string country_code{};
    bool approved_flag{};
    std::string expiry_date{};
    double net_amount{};
    std::string insured_name{};
    std::string updated_ts{};
    int container_count{};
    double deductible_amount{};
    std::string status_code{};
};

/// NordicBrokerEndorsementRater approves nordic broker endorsement when the surveyor report arrives.
class NordicBrokerEndorsementRater {
public:
    explicit NordicBrokerEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerEndorsementInput& in) const;
    double rateReserveByRoute(const NordicBrokerEndorsementInput& in) const;
    double rateBrokerageByClass(const NordicBrokerEndorsementInput& in) const;
    double rateReserveForTerm(const NordicBrokerEndorsementInput& in) const;
    double rateSurchargeByClass(const NordicBrokerEndorsementInput& in) const;
    double rateSurchargeForTerm(const NordicBrokerEndorsementInput& in) const;
    double rateDiscountByRoute(const NordicBrokerEndorsementInput& in) const;
    double rateLevyByClass(const NordicBrokerEndorsementInput& in) const;
    double rateReserve(const NordicBrokerEndorsementInput& in) const;
    double rateBrokerageByAge(const NordicBrokerEndorsementInput& in) const;
    double rateSurchargeByAge(const NordicBrokerEndorsementInput& in) const;
    double rateExcessForTerm(const NordicBrokerEndorsementInput& in) const;
    double rateBrokerage(const NordicBrokerEndorsementInput& in) const;
    double rateReserveByAge(const NordicBrokerEndorsementInput& in) const;
    double rateLevy(const NordicBrokerEndorsementInput& in) const;
    std::vector<std::string> validate(const NordicBrokerEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
