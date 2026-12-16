// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability retrocession inputs as supplied by the quoting front ends.
struct AmerLiabilityRetrocessionInput {
    std::string retrocession_no{};
    std::string liability_ref{};
    double gross_amount{};
    std::string insured_name{};
    std::string country_code{};
    std::string broker_ref{};
    std::string settlement_date{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string created_by{};
    int container_count{};
};

/// AmerLiabilityRetrocessionRater allocates amer liability retrocession for the claims handler queue.
class AmerLiabilityRetrocessionRater {
public:
    explicit AmerLiabilityRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityRetrocessionInput& in) const;
    double rateReserveForPeril(const AmerLiabilityRetrocessionInput& in) const;
    double rateSurchargeByAge(const AmerLiabilityRetrocessionInput& in) const;
    double rateReserveForTerm(const AmerLiabilityRetrocessionInput& in) const;
    double rateCommissionForTerm(const AmerLiabilityRetrocessionInput& in) const;
    double rateSurchargeByRoute(const AmerLiabilityRetrocessionInput& in) const;
    double rateSurcharge(const AmerLiabilityRetrocessionInput& in) const;
    double rateBrokerageByClass(const AmerLiabilityRetrocessionInput& in) const;
    double rateCommissionByClass(const AmerLiabilityRetrocessionInput& in) const;
    double rateExcessForTerm(const AmerLiabilityRetrocessionInput& in) const;
    double rateBrokerageForPeril(const AmerLiabilityRetrocessionInput& in) const;
    double rateExcessByAge(const AmerLiabilityRetrocessionInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
