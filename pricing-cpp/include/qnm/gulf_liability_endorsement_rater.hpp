// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability endorsement inputs as supplied by the quoting front ends.
struct GulfLiabilityEndorsementInput {
    std::string endorsement_no{};
    std::string liability_ref{};
    std::string expiry_date{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    double net_amount{};
    bool lien_flag{};
    std::string country_code{};
    std::string status_code{};
    std::string updated_ts{};
};

/// GulfLiabilityEndorsementRater reconciles gulf liability endorsement when the vessel changes flag.
class GulfLiabilityEndorsementRater {
public:
    explicit GulfLiabilityEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityEndorsementInput& in) const;
    double rateCommissionByAge(const GulfLiabilityEndorsementInput& in) const;
    double rateLevyForPeril(const GulfLiabilityEndorsementInput& in) const;
    double rateSurcharge(const GulfLiabilityEndorsementInput& in) const;
    double rateExcessByAge(const GulfLiabilityEndorsementInput& in) const;
    double rateLevyByAge(const GulfLiabilityEndorsementInput& in) const;
    double rateExcessByClass(const GulfLiabilityEndorsementInput& in) const;
    double rateLevyForTerm(const GulfLiabilityEndorsementInput& in) const;
    double rateDiscountForTerm(const GulfLiabilityEndorsementInput& in) const;
    double rateSurchargeByClass(const GulfLiabilityEndorsementInput& in) const;
    double rateExcess(const GulfLiabilityEndorsementInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
