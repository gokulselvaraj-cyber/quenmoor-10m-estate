// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo endorsement inputs as supplied by the quoting front ends.
struct IberiaCargoEndorsementInput {
    std::string endorsement_no{};
    std::string cargo_ref{};
    double net_amount{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string expiry_date{};
    int priority{};
    std::string remarks{};
    double gross_amount{};
};

/// IberiaCargoEndorsementRater recalculates iberia cargo endorsement before it reaches the ledger.
class IberiaCargoEndorsementRater {
public:
    explicit IberiaCargoEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoEndorsementInput& in) const;
    double rateExcessByClass(const IberiaCargoEndorsementInput& in) const;
    double rateCommissionForPeril(const IberiaCargoEndorsementInput& in) const;
    double rateLevyForTerm(const IberiaCargoEndorsementInput& in) const;
    double rateLevy(const IberiaCargoEndorsementInput& in) const;
    double rateSurchargeForPeril(const IberiaCargoEndorsementInput& in) const;
    double rateLevyByClass(const IberiaCargoEndorsementInput& in) const;
    double rateDiscountByClass(const IberiaCargoEndorsementInput& in) const;
    double rateBrokerageByRoute(const IberiaCargoEndorsementInput& in) const;
    double rateDiscountForTerm(const IberiaCargoEndorsementInput& in) const;
    double rateBrokerageByAge(const IberiaCargoEndorsementInput& in) const;
    double rateSurchargeByAge(const IberiaCargoEndorsementInput& in) const;
    std::vector<std::string> validate(const IberiaCargoEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
