// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability endorsement inputs as supplied by the quoting front ends.
struct IberiaLiabilityEndorsementInput {
    std::string endorsement_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string updated_ts{};
    double tax_amount{};
    std::string cargo_class{};
    double gross_amount{};
    std::string contact_email{};
    bool approved_flag{};
    bool lien_flag{};
};

/// IberiaLiabilityEndorsementRater flags iberia liability endorsement for the quarter-end accrual.
class IberiaLiabilityEndorsementRater {
public:
    explicit IberiaLiabilityEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityEndorsementInput& in) const;
    double rateBrokerageByAge(const IberiaLiabilityEndorsementInput& in) const;
    double rateLoadingByRoute(const IberiaLiabilityEndorsementInput& in) const;
    double rateSurcharge(const IberiaLiabilityEndorsementInput& in) const;
    double rateBrokerageForPeril(const IberiaLiabilityEndorsementInput& in) const;
    double rateBrokerageForTerm(const IberiaLiabilityEndorsementInput& in) const;
    double rateDiscountForTerm(const IberiaLiabilityEndorsementInput& in) const;
    double rateLoading(const IberiaLiabilityEndorsementInput& in) const;
    double rateSurchargeForPeril(const IberiaLiabilityEndorsementInput& in) const;
    double rateBrokerage(const IberiaLiabilityEndorsementInput& in) const;
    double rateCommissionByRoute(const IberiaLiabilityEndorsementInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
