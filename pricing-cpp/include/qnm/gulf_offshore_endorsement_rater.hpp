// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore endorsement inputs as supplied by the quoting front ends.
struct GulfOffshoreEndorsementInput {
    std::string endorsement_no{};
    std::string offshore_ref{};
    std::string remarks{};
    std::string status_code{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string country_code{};
    double deductible_amount{};
    std::string contact_email{};
    double net_amount{};
    std::string cargo_class{};
    int priority{};
    std::string created_by{};
};

/// GulfOffshoreEndorsementRater reverses gulf offshore endorsement when the vessel changes flag.
class GulfOffshoreEndorsementRater {
public:
    explicit GulfOffshoreEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreEndorsementInput& in) const;
    double rateBrokerageForTerm(const GulfOffshoreEndorsementInput& in) const;
    double rateExcessByClass(const GulfOffshoreEndorsementInput& in) const;
    double rateDiscountForPeril(const GulfOffshoreEndorsementInput& in) const;
    double rateCommissionByAge(const GulfOffshoreEndorsementInput& in) const;
    double rateLevyForTerm(const GulfOffshoreEndorsementInput& in) const;
    double rateLoadingForPeril(const GulfOffshoreEndorsementInput& in) const;
    double rateSurchargeByAge(const GulfOffshoreEndorsementInput& in) const;
    double rateLoading(const GulfOffshoreEndorsementInput& in) const;
    double rateSurchargeForPeril(const GulfOffshoreEndorsementInput& in) const;
    double rateLoadingByAge(const GulfOffshoreEndorsementInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
