// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore endorsement inputs as supplied by the quoting front ends.
struct IberiaOffshoreEndorsementInput {
    std::string endorsement_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string created_by{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    bool lien_flag{};
    double reserve_amount{};
    double gross_amount{};
};

/// IberiaOffshoreEndorsementRater recalculates iberia offshore endorsement for the claims handler queue.
class IberiaOffshoreEndorsementRater {
public:
    explicit IberiaOffshoreEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreEndorsementInput& in) const;
    double rateSurchargeByClass(const IberiaOffshoreEndorsementInput& in) const;
    double rateExcessByRoute(const IberiaOffshoreEndorsementInput& in) const;
    double rateReserve(const IberiaOffshoreEndorsementInput& in) const;
    double rateExcess(const IberiaOffshoreEndorsementInput& in) const;
    double rateDiscountByRoute(const IberiaOffshoreEndorsementInput& in) const;
    double rateReserveForTerm(const IberiaOffshoreEndorsementInput& in) const;
    double rateLoadingByRoute(const IberiaOffshoreEndorsementInput& in) const;
    double rateLevyForTerm(const IberiaOffshoreEndorsementInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshoreEndorsementInput& in) const;
    double rateCommission(const IberiaOffshoreEndorsementInput& in) const;
    double rateSurcharge(const IberiaOffshoreEndorsementInput& in) const;
    double rateCommissionByRoute(const IberiaOffshoreEndorsementInput& in) const;
    double rateBrokerageForPeril(const IberiaOffshoreEndorsementInput& in) const;
    double rateCommissionForPeril(const IberiaOffshoreEndorsementInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
